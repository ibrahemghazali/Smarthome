#ifndef __SMART_HOME_H__
#define __SMART_HOME_H__
/*****************************************
 *@breif: this is SmartHome, the room application (dht11, mqtt, commands)
 *@Author: Ibraheem El-Ghazali
 ***************************************/

/***********************SECTION:Includes************************/
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "esp_err.h"

/***********************SECTION:macro definitions****************/
#define SMARTHOME_ROOM_NAME "room0" // room
#define SMARTHOME_DHT_GPIO 26
#define SMARTHOME_BROKER_URI "mqtts://192.168.1.6:8883"
#define SMARTHOME_USE_TLS 0
#define SMARTHOME_KEEPALIVE_S 2
#define SMARTHOME_APP_CORE 0

#define SMARTHOME_TOPIC_MAX 64
#define SMARTHOME_NAME_MAX 24
#define SMARTHOME_DATA_MAX 48
#define SMARTHOME_PUB_QUEUE_LEN 16
#define SMARTHOME_CMD_QUEUE_LEN 8
#define SMARTHOME_CMD_PAYLOAD_MAX 32
#define SMARTHOME_MAX_COMMANDS 8
#define SMARTHOME_PUBACK_TIMEOUT_MS 2000
#define SMARTHOME_DHT_PERIOD_MS 2000
#define SMARTHOME_DHT_THRESHOLD 10 /* tenths: publish when the change is >= 1.0 */

/***********************SECTION:type definitions****************/
typedef enum
{
    SH_SUCCESS = 0,
    SH_FAILURE = 1
} SmartHomeRet_t;

/* who sent the command, echoed back in cmd_ret (must match the controller) */
typedef enum
{
    SH_EXECUTOR_GUI = 0,
    SH_EXECUTOR_VOICE = 1
} SmartHomeExecutor_t;

/* command ids, must match COMMAND_ID in the controller (common.hpp) */
typedef enum
{
    SH_CMD_TURN_OFF_LIGHT = 0,
    SH_CMD_TURN_ON_LIGHT = 1,
    SH_CMD_SET_LIGHT_BRIGHTNESS = 2,
    SH_CMD_PING = 3,
    SH_CMD_INVALID = 255
} SmartHomeCmdId_t;

/* handler: payload is passed by pointer with its size */
typedef SmartHomeRet_t (*SmartHomeCmdHandler_t)(uint8_t payload_size, char *payload);

/* called every time the room enters operation mode, use it to republish your states */
typedef void (*SmartHomeResync_t)(void);

/* message stored in the publish queue, all fields are copied by value, data is binary */
typedef struct
{
    char topic[SMARTHOME_TOPIC_MAX];
    uint8_t data[SMARTHOME_DATA_MAX];
    uint8_t size;
    bool retain;
    uint8_t qos;
} SmartHomePublisherData_t;

/* command received from the controller, frame on /<room>/cmd is [executor][id][payload...] */
typedef struct
{
    uint8_t executor;
    uint8_t id;
    uint8_t payload_size;
    char payload[SMARTHOME_CMD_PAYLOAD_MAX];
} SmartHomeCommand_t;

/***********************SECTION:function delclerations****************/

/***
 * @brief: init the queues, mqtt client (with the LWT) and the wifi callbacks,
 *         creates no task and registers no command
 * @para: void
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t SmartHome_init(void);

/***
 * @brief: connect wifi and mqtt and start the tasks (publisher, dht, cmd)
 * @para: void
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t SmartHome_start(void);

/***
 * @brief: register a command handler, call it after SmartHome_init
 * @para: id of the command (second byte of the frame on /<room>/cmd)
 * @para: handler to run
 * @ret: ESP_OK on success, or ESP_FAIL if the table is full or the id is already registered
 ***/
esp_err_t SmartHome_register_task(uint8_t id, SmartHomeCmdHandler_t handler);

/***
 * @brief: publish a value on /<room>/state/<name>, the bytes are copied (pass by pointer)
 * @para: name of the state (e.g. "led")
 * @para: pointer to the value, e.g. &my_int16 or &my_uint8
 * @para: size of the value in bytes
 * @para: retain flag
 * @para: qos
 * @ret: ESP_OK if queued, or ESP_FAIL on failure
 ***/
esp_err_t SmartHome_publish_state(const char *name, const void *value, uint8_t size, bool retain, uint8_t qos);

/***
 * @brief: publish a log line on /<room>/log (raw text, not retained)
 * @para: text to publish
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t SmartHome_logger_publish(const char *text);

#endif /*__SMART_HOME_H__*/