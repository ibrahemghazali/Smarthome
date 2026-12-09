#ifndef _WIFI_STA_H_
#define _WIFI_STA_H_
/*****************************************
 *@breif: this is wifi_sta for
 *@Author: Ibraheem El-Ghazali
 * created at Tue Nov 17 04:33:09 PM EET 2026
 ***************************************/

/*************************SECTION:includes******************************/
#include <string.h>
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "esp_system.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "esp_netif.h"

#include "lwip/sockets.h"
#include "lwip/netdb.h"

/*************************SECTION:macro defintions******************************/

/*************************SECTION:macro functions******************************/

/*************************SECTION:user-defined data types******************************/
typedef enum
{
    WIFI_DISCONNECTED,
    WIFI_CONNECTING,
    WIFI_CONNECTED,
    WIFI_GOT_IP
} wifi_status_t;

/*************************SECTION:function decleration******************************/

/*
 * @brief Initialize WiFi in station mode and connect to the specified router.
 *
 * This function initializes the WiFi driver, configures it to operate in station mode,
 * and attempts to connect to the specified WiFi network using the provided SSID and password.
 * It also sets up event handlers to monitor the connection status and waits for either a successful
 * connection or a failure before returning.
 *
 * @return ESP_OK on successful initialization and connection, or an appropriate error code on failure.
 */
esp_err_t esp_wifi_sta_init();

/**
 * @brief Deinitialize WiFi in station mode.
 *
 * This function deinitializes the WiFi driver and frees up any resources allocated for WiFi operation.
 *
 * @return ESP_OK on successful deinitialization, or an appropriate error code on failure.
 */
esp_err_t esp_wifi_sta_deinit();

/**
 * @brief:this is used to get wifi status
 * @param :none
 * @ret :wifi_status_t
 */
wifi_status_t wifi_sta_get_status();
/***
 * @brief:this used to connect wifi_sta
 * @para: void
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t esp_wifi_sta_connect();

/**
 * @brief:this used to disconnect the wifi_sta
 * @para: void
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t esp_wifi_sta_disconnect();

/**
 * @brief:this used to register a callback function to be called when the wifi_sta is connected
 * @para: pointer to function
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t on_connnect(void (*fun)(void));

/**
 * @brief:this used to register a callback function to be called when the wifi_sta is disconnected
 * @para: pointer to function
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t on_disconnect(void (*fun)(void));

/**
 * @brief:this used to register a callback function to be called when the wifi_sta connection is failed
 * @para: pointer to function
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t on_connection_failed(void (*fun)(void));

#endif /*_WIFI_STA_H_*/