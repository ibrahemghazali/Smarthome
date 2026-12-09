/*****************************************
 *@breif: this is the source for SmartHome
 *@Author: Ibraheem El-Ghazali
 ***************************************/

/***********************SECTION:Includes************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/event_groups.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "dht.h"

#include "SmartRoom.h"
#include "MqttsClient.h"
#include "wifi_sta.h"
#define SMARTHOME_LED_GPIO 27
/***********************SECTION:private data****************/
#define TAG "SmartHome"

#define BIT_WIFI_UP (1 << 0)
#define BIT_MQTT_UP (1 << 1)

#define VALUE_INVALID INT16_MIN

typedef struct
{
    uint8_t id;
    SmartHomeCmdHandler_t handler;
} CmdEntry_t;

static QueueHandle_t s_pub_queue;
static QueueHandle_t s_cmd_queue;
static EventGroupHandle_t s_events;
static CmdEntry_t s_cmds[SMARTHOME_MAX_COMMANDS];
static uint8_t s_cmd_count = 0;
static MqttsClient_t s_client;
static volatile bool s_led_on = false;
static volatile int16_t s_temp = VALUE_INVALID; /* tenths of a degree */
static volatile int16_t s_hum = VALUE_INVALID;  /* tenths of a percent */

/* the esp-mqtt config only stores pointers, so these buffers must stay alive */
static char s_topic_status[SMARTHOME_TOPIC_MAX];
static char s_topic_led[SMARTHOME_TOPIC_MAX];
static char s_topic_temp[SMARTHOME_TOPIC_MAX];
static char s_topic_hum[SMARTHOME_TOPIC_MAX];
static char s_topic_cmd[SMARTHOME_TOPIC_MAX];
static char s_topic_cmd_ret[SMARTHOME_TOPIC_MAX];
static char s_topic_log[SMARTHOME_TOPIC_MAX];
static char s_client_id[SMARTHOME_TOPIC_MAX];

/* LWT payload: status 0 = offline (one byte) */
static const char s_lwt_offline[1] = {0};

#if SMARTHOME_USE_TLS
/* CMake: idf_component_register(... EMBED_TXTFILES "ca.crt") */
extern const char ca_pem_start[] asm("_binary_ca_crt_start");
#endif

/***********************SECTION:helpers****************/

/* copy a binary publish message into the queue, never blocks the caller for long */
static esp_err_t enqueue_publish(const char *topic, const void *data, size_t size, bool retain, uint8_t qos)
{
    if (size > SMARTHOME_DATA_MAX)
    {
        return ESP_FAIL;
    }
    SmartHomePublisherData_t msg;
    memset(&msg, 0, sizeof(msg));
    strncpy(msg.topic, topic, sizeof(msg.topic) - 1);
    memcpy(msg.data, data, size);
    msg.size = (uint8_t)size;
    msg.retain = retain;
    msg.qos = qos;

    if (pdTRUE != xQueueSend(s_pub_queue, &msg, pdMS_TO_TICKS(50)))
    {
        ESP_LOGW(TAG, "publish queue full, dropped %s", topic);
        return ESP_FAIL;
    }
    return ESP_OK;
}

/* int16_t is sent little endian (2 bytes) */
static esp_err_t enqueue_i16(const char *topic, int16_t value, bool retain, uint8_t qos)
{
    uint8_t b[2];
    b[0] = (uint8_t)((uint16_t)value & 0xFF);
    b[1] = (uint8_t)(((uint16_t)value >> 8) & 0xFF);

    return enqueue_publish(topic, b, sizeof(b), retain, qos);
}

static esp_err_t enqueue_u8(const char *topic, uint8_t value, bool retain, uint8_t qos)
{
    return enqueue_publish(topic, &value, 1, retain, qos);
}

static void publish_led_state(void)
{
    enqueue_u8(s_topic_led, s_led_on ? 1 : 0, true, 1);
}

static void publish_temp_hum(void)
{
    if (VALUE_INVALID != s_temp)
    {
        enqueue_i16(s_topic_temp, s_temp, true, 1);
    }
    if (VALUE_INVALID != s_hum)
    {
        enqueue_i16(s_topic_hum, s_hum, true, 1);
    }
    enqueue_i16(s_topic_temp, 20, true, 1);
    enqueue_i16(s_topic_hum, 50, true, 1);
}

/***********************SECTION:mqtt and wifi callbacks****************/

void on_mqtt_connected(MqttsClient_t *client)
{
    (void)client;
    MqttsClient_subscribe(&s_client, s_topic_cmd, 1);

    xEventGroupSetBits(s_events, BIT_MQTT_UP);
}

static void on_mqtt_disconnected(MqttsClient_t *client)
{
    (void)client;
    xEventGroupClearBits(s_events, BIT_MQTT_UP);
}

static void on_mqtt_message(MqttsClient_t *client, MqttMessage_t msg)
{
    (void)client;
    if (NULL == msg.topic || NULL == msg.data || msg.data_len < 2)
    {
        return;
    }
    if (0 != strcmp(msg.topic, s_topic_cmd))
    {
        return;
    }

    const uint8_t *raw = (const uint8_t *)msg.data;
    size_t payload_len = (size_t)msg.data_len - 2;
    if (payload_len > SMARTHOME_CMD_PAYLOAD_MAX)
    {
        return;
    }

    SmartHomeCommand_t cmd;
    memset(&cmd, 0, sizeof(cmd));
    cmd.executor = raw[0];
    cmd.id = raw[1];
    cmd.payload_size = (uint8_t)payload_len;
    if (payload_len > 0)
    {
        memcpy(cmd.payload, raw + 2, payload_len);
    }

    xQueueSend(s_cmd_queue, &cmd, 0);
}

static void on_wifi_connected(void)
{
    xEventGroupSetBits(s_events, BIT_WIFI_UP);
}

static void on_wifi_disconnected(void)
{
    xEventGroupClearBits(s_events, BIT_WIFI_UP);
}

/***********************SECTION:tasks****************/

static void publisher_task(void *arg)
{
    (void)arg;
    SmartHomePublisherData_t msg;
    bool operation = false;

    for (;;)
    {
        EventBits_t bits = xEventGroupGetBits(s_events);
        bool both_up = (bits & BIT_WIFI_UP) && (bits & BIT_MQTT_UP);

        if (both_up && !operation)
        {
            /* entering operation mode: overwrite the retained LWT (1 = online), then resync */
            operation = true;
            const char online = 1;
            MqttsClient_publish(&s_client, s_topic_status, &online, 1, 0, true);
            publish_led_state();
            publish_temp_hum();
            ESP_LOGI(TAG, "operation mode");
        }
        else if (!both_up && operation)
        {
            operation = false; /* idle mode, the broker sends the LWT if the link died */
            ESP_LOGW(TAG, "idle mode");
        }

        if (pdTRUE == xQueueReceive(s_pub_queue, &msg, pdMS_TO_TICKS(200)))
        {
            if (operation)
            {
                MqttsClient_publish(&s_client, msg.topic, (const char *)msg.data,
                                    msg.size, msg.qos, msg.retain);
            }
            /* in idle mode the message is dropped: the full state is republished on reconnect */
        }
    }
}

static void dht_task(void *arg)
{
    (void)arg;
    for (;;)
    {
        int16_t hum = 5;
        int16_t temp = 15;
        // esp_err_t err = dht_read_data(DHT_TYPE_DHT11, SMARTHOME_DHT_GPIO, &hum, &temp);
        esp_err_t err = ESP_OK; /* fake data for testing without a sensor */
        if (ESP_OK == err)
        {
            if (VALUE_INVALID == s_temp || abs(temp - s_temp) >= SMARTHOME_DHT_THRESHOLD)
            {
                s_temp = temp;
                enqueue_i16(s_topic_temp, temp, true, 1);
            }
            if (VALUE_INVALID == s_hum || abs(hum - s_hum) >= SMARTHOME_DHT_THRESHOLD)
            {
                s_hum = hum;
                enqueue_i16(s_topic_hum, hum, true, 1);
            }
        }
        else
        {
            ESP_LOGW(TAG, "dht read failed: %s", esp_err_to_name(err));
        }
        vTaskDelay(pdMS_TO_TICKS(SMARTHOME_DHT_PERIOD_MS));
    }
}

static void cmd_task(void *arg)
{
    (void)arg;
    SmartHomeCommand_t cmd;
    for (;;)
    {
        if (pdTRUE != xQueueReceive(s_cmd_queue, &cmd, portMAX_DELAY))
        {
            continue;
        }

        SmartHomeRet_t ret = SH_FAILURE;
        for (uint8_t i = 0; i < s_cmd_count; i++)
        {
            printf("s_cmds[i].id=%i -- cmd.id=%i", s_cmds[i].id, cmd.id);
            if (s_cmds[i].id == cmd.id)
            {
                ret = s_cmds[i].handler(cmd.payload_size, cmd.payload);
                break;
            }
        }

        uint8_t reply[3];
        reply[0] = cmd.executor;
        reply[1] = cmd.id;
        reply[2] = (uint8_t)ret;

        enqueue_publish(s_topic_cmd_ret, reply, sizeof(reply), false, 1);
    }
}

/***********************SECTION:public api****************/

void SmartHome_led_set(bool on)
{
    gpio_set_level(SMARTHOME_LED_GPIO, on ? 1 : 0);
    bool changed = (s_led_on != on);
    s_led_on = on;
    if (changed)
    {
        publish_led_state(); /* led status changed event */
    }
}

esp_err_t SmartHome_register_task(uint8_t id, SmartHomeCmdHandler_t handler)
{
    if (NULL == handler || s_cmd_count >= SMARTHOME_MAX_COMMANDS)
    {
        return ESP_FAIL;
    }
    for (uint8_t i = 0; i < s_cmd_count; i++)
    {
        if (s_cmds[i].id == id)
        {
            return ESP_FAIL; /* duplicate id */
        }
    }
    s_cmds[s_cmd_count].id = id;
    s_cmds[s_cmd_count].handler = handler;
    s_cmd_count++;
    return ESP_OK;
}

esp_err_t SmartHome_logger_publish(const char *text)
{
    if (NULL == text || NULL == s_pub_queue)
    {
        return ESP_FAIL;
    }
    return enqueue_publish(s_topic_log, text, strlen(text), false, 0);
}

esp_err_t SmartHome_init(void)
{
    /* topics */
    snprintf(s_topic_status, sizeof(s_topic_status), "/%s/status", SMARTHOME_ROOM_NAME);
    snprintf(s_topic_led, sizeof(s_topic_led), "/%s/led", SMARTHOME_ROOM_NAME);
    snprintf(s_topic_temp, sizeof(s_topic_temp), "/%s/temperature", SMARTHOME_ROOM_NAME);
    snprintf(s_topic_hum, sizeof(s_topic_hum), "/%s/humidity", SMARTHOME_ROOM_NAME);
    snprintf(s_topic_cmd, sizeof(s_topic_cmd), "/%s/cmd", SMARTHOME_ROOM_NAME);
    snprintf(s_topic_cmd_ret, sizeof(s_topic_cmd_ret), "/%s/cmd_ret", SMARTHOME_ROOM_NAME);
    /* rtos objects */
    s_pub_queue = xQueueCreate(SMARTHOME_PUB_QUEUE_LEN, sizeof(SmartHomePublisherData_t));
    s_cmd_queue = xQueueCreate(SMARTHOME_CMD_QUEUE_LEN, sizeof(SmartHomeCommand_t));
    s_events = xEventGroupCreate();
    if (NULL == s_pub_queue || NULL == s_cmd_queue || NULL == s_events)
    {
        ESP_LOGE(TAG, "failed to create rtos objects");
        return ESP_FAIL;
    }
    /* led pin */
    gpio_config_t io = {
        .pin_bit_mask = (1ULL << SMARTHOME_LED_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };

    if (ESP_OK != gpio_config(&io))
    {
        return ESP_FAIL;
    }
    gpio_set_level(SMARTHOME_LED_GPIO, 0);

    memset(&s_client, 0, sizeof(s_client));
    s_client.mqtt_cfg.broker.address.uri = SMARTHOME_BROKER_URI;
    s_client.mqtt_cfg.credentials.client_id = s_client_id;
    s_client.mqtt_cfg.session.keepalive = SMARTHOME_KEEPALIVE_S;
    s_client.mqtt_cfg.session.last_will.topic = s_topic_status;
    s_client.mqtt_cfg.session.last_will.msg = s_lwt_offline;
    s_client.mqtt_cfg.session.last_will.msg_len = 1;
    s_client.mqtt_cfg.session.last_will.qos = 1;
    s_client.mqtt_cfg.session.last_will.retain = true;

    s_client.on_connection = on_mqtt_connected;
    s_client.on_disconnection = on_mqtt_disconnected;
    s_client.on_message = on_mqtt_message;
    if (ESP_OK != MqttsClient_init(&s_client))
    {
        ESP_LOGE(TAG, "mqtt init failed");
        return ESP_FAIL;
    }
    else
    {
    }

    /* wifi callbacks (names as declared in wifi_sta.h) */
    on_connnect(on_wifi_connected);
    on_disconnect(on_wifi_disconnected);

    /* no command is registered here, main registers them */
    return ESP_OK;
}

esp_err_t SmartHome_start(void)
{

    if (pdPASS != xTaskCreatePinnedToCore(publisher_task, "publisher", 4096, NULL, 5, NULL, SMARTHOME_APP_CORE) ||
        pdPASS != xTaskCreatePinnedToCore(cmd_task, "cmd", 4096, NULL, 5, NULL, SMARTHOME_APP_CORE) ||
        pdPASS != xTaskCreatePinnedToCore(dht_task, "dht", 4096, NULL, 4, NULL, SMARTHOME_APP_CORE))
    {
        ESP_LOGE(TAG, "failed to create tasks");
        return ESP_FAIL;
    }

    if (ESP_OK != esp_wifi_sta_init())
    {
        ESP_LOGE(TAG, "wifi init failed");
        return ESP_FAIL;
    }

    /* esp-mqtt reconnects by itself after this, so there is no retry loop here */
    return MqttsClient_connect(&s_client);
}