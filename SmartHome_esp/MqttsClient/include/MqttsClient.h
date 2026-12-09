
#ifndef __MQTTS_CLIENT_H__
#define __MQTTS_CLIENT_H__
/*****************************************
 *@breif: this is MqttsClient for
 *@Author: Ibraheem El-Ghazali
 * created at Tue Nov 17 09:22:15 PM EET 2026
 ***************************************/

/***********************SECTION:Includes************************/
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "esp_system.h"
#include "esp_event.h"
#include "esp_log.h"
#include "mqtt_client.h"
#include "../../MqttCommon/MqttCommon.h"
/***********************SECTION:macro definitions****************/

/***********************SECTION:macro functions****************/

/***********************SECTION:type definitions****************/
typedef struct MqttsClient MqttsClient_t;
struct MqttsClient
{
    // this not assigned by user
    esp_mqtt_client_handle_t client;

    esp_mqtt_client_config_t mqtt_cfg;
    void (*on_connection)(MqttsClient_t *client);
    void (*on_disconnection)(MqttsClient_t *client);
    void (*on_subscribe)(MqttsClient_t *client);
    void (*on_unsubscribe)(MqttsClient_t *client);
    void (*on_message)(MqttsClient_t *client, MqttMessage_t msg);
    void (*on_publish)(MqttsClient_t *client);
};
/***********************SECTION:function delclerations****************/

/***
 * @brief:this used to init the MqttsClient
 * @para: a pointer to MqttsClient_t
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t MqttsClient_init(MqttsClient_t *MqttsClient_obj);

/***
 * @brief:this used to connect the MqttsClient to the broker
 * @para: a pointer to MqttsClient_t
 * @ret: ESP_OK on success, or ESP_FAIL on failureK
 ***/
esp_err_t MqttsClient_connect(MqttsClient_t *MqttsClient_obj);

/***
 * @brief:this used to disconnect the MqttsClient from the broker
 * @para: a pointer to MqttsClient_t
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t MqttsClient_disconnect(MqttsClient_t *MqttsClient_obj);

/***
 * @brief:this used to make the client subscribe to a topic
 * @para: a pointer to MqttsClient_t
 * @param:topic to subscribe too
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t MqttsClient_subscribe(MqttsClient_t *MqttsClient_obj, const char *topic, uint8_t qos);

/***
 * @brief:this used to make the client unsubscribe from a topic
 * @para: a pointer to MqttsClient_t
 * @param:topic to unsubscribe from
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t MqttsClient_unsubscribe(MqttsClient_t *MqttsClient_obj, const char *topic);

/***
 * @brief:this used to publish a message on a topic
 * @para: a pointer to MqttsClient_t
 * @param: topic to publish on
 * @param: data to publish
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t MqttsClient_publish(MqttsClient_t *MqttsClient_obj, const char *topic, const char *data, uint8_t size, uint8_t qos, bool retain);

#endif /*__MQTTS_CLIENT_H__*/