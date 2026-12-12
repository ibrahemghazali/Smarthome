#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "esp_log.h"
#include "nvs_flash.h"
#include "driver/ledc.h"
#include "SmartRoom.h"

#define TAG "main"

#define LED_GPIO 25
#define LED_LEDC_TIMER LEDC_TIMER_0
#define LED_LEDC_MODE LEDC_LOW_SPEED_MODE
#define LED_LEDC_CHANNEL LEDC_CHANNEL_0
#define LED_LEDC_RES LEDC_TIMER_8_BIT
#define LED_LEDC_FREQ_HZ 5000

/* ---------- led, owned by main ---------- */

static volatile uint8_t s_brightness = 255; /* level used by LED ON */
static volatile uint8_t s_led_on = 0;

static void led_apply(uint8_t duty)
{
    ledc_set_duty(LED_LEDC_MODE, LED_LEDC_CHANNEL, duty);
    ledc_update_duty(LED_LEDC_MODE, LED_LEDC_CHANNEL);
}

static esp_err_t led_init(void)
{
    ledc_timer_config_t timer = {
        .speed_mode = LED_LEDC_MODE,
        .timer_num = LED_LEDC_TIMER,
        .duty_resolution = LED_LEDC_RES,
        .freq_hz = LED_LEDC_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    if (ESP_OK != ledc_timer_config(&timer))
    {
        return ESP_FAIL;
    }

    ledc_channel_config_t ch = {
        .gpio_num = LED_GPIO,
        .speed_mode = LED_LEDC_MODE,
        .channel = LED_LEDC_CHANNEL,
        .timer_sel = LED_LEDC_TIMER,
        .intr_type = LEDC_INTR_DISABLE,
        .duty = 0,
        .hpoint = 0,
    };
    if (ESP_OK != ledc_channel_config(&ch))
    {
        return ESP_FAIL;
    }
    return ESP_OK;
}

/* ---------- command handlers, registered below ---------- */

static SmartHomeRet_t cmd_led_on(uint8_t payload_size, char *payload)
{
    (void)payload_size;
    (void)payload;
    s_led_on = 1;
    led_apply(s_brightness);
    printf("LED ON (brightness %u)\n", s_brightness);
    return SH_SUCCESS;
}

static SmartHomeRet_t cmd_led_off(uint8_t payload_size, char *payload)
{
    (void)payload_size;
    (void)payload;
    s_led_on = 0;
    led_apply(0);
    printf("led off\n");
    return SH_SUCCESS;
}

static SmartHomeRet_t cmd_led_set_brightness(uint8_t payload_size, char *payload)
{
    int value = 0;
    printf("Executing cmd_led_set_brightness with payload_size=%u\n", payload_size);
    if (payload == NULL || payload_size == 0)
    {
        ESP_LOGE(TAG, "set brightness: bad payload");
        return SH_FAILURE;
    }
    else
    {
        value = payload[1];
        if (value < 0)
        {
            value = 0;
        }
        if (value > 255)
        {

            value = 255;
        }

        s_brightness = (uint8_t)value;
        s_led_on = (value > 0);
        led_apply(s_brightness);
        printf("LED brightness %d\n", value);
        return SH_SUCCESS;
    }
}

void app_main(void)
{
    esp_err_t err = nvs_flash_init();
    if (ESP_ERR_NVS_NO_FREE_PAGES == err || ESP_ERR_NVS_NEW_VERSION_FOUND == err)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);

    if (ESP_OK != SmartHome_init())
    {
        ESP_LOGE(TAG, "SmartHome_init failed");
        return;
    }

    if (ESP_OK != led_init())
    {
        ESP_LOGE(TAG, "led_init failed");
        return;
    }

    SmartHome_register_task(SH_CMD_TURN_ON_LIGHT, cmd_led_on);
    SmartHome_register_task(SH_CMD_TURN_OFF_LIGHT, cmd_led_off);
    SmartHome_register_task(SH_CMD_SET_LIGHT_BRIGHTNESS, cmd_led_set_brightness);

    if (ESP_OK != SmartHome_start())
    {
        ESP_LOGE(TAG, "SmartHome_start failed");
    }
}