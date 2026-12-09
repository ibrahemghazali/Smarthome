#ifndef __MQTT_COMMON_H__
#define __MQTT_COMMON_H__

/*****************************************
 *@breif: this is MqttClient for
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
/***********************SECTION:macro definitions****************/

/***********************SECTION:macro functions****************/

/***********************SECTION:type definitions****************/
typedef struct MqttClient MqttClient_t;
typedef struct
{
    uint8_t topic_len;
    char *topic;
    uint8_t data_len;
    char *data;

} MqttMessage_t;

/***********************SECTION:function delclerations****************/


#endif /*__MQTT_COMMON_H__*/