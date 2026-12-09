/************************* INCLUDES ******************************/
#include "esp_err.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "include/wifi_sta.h"
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

/************************* MACROS ******************************/
#define ROUTER_SSID "your wifi"
#define PASSWORD "your password"

#define WIFI_CONNECTED BIT0
#define WIFI_FAILED_TO_CONNECT BIT1

#define MAX_RETRY 15

/************************* STATIC VARIABLES ******************************/
static EventGroupHandle_t wifi_events = NULL;
static uint8_t retry_counter = 0;
static volatile wifi_status_t wifi_status = WIFI_DISCONNECTED;

static void (*on_connect_handler)(void) = NULL;
static void (*on_disconnect_handler)(void) = NULL;
static void (*on_connection_failed_handler)(void) = NULL;
/************************* STATIC FUNCTION DECLARATIONS ******************************/

/*
 * @brief Handle WiFi events.
 *
 * This function is called when a WiFi event occurs.
 *
 * @param arg A pointer to the argument passed to the event handler.
 * @param event_base The base of the event.
 * @param event_id The ID of the event.
 * @param event_data A pointer to the data associated with the event.
 */
static void wifi_event_handler(void *arg,
                               esp_event_base_t event_base,
                               int32_t event_id,
                               void *event_data);

/*
*@breif :ip event handler, it will be called when the station gets an IP address from the router, it will set the WIFI_CONNECTED bit in the wifi_events event group to unblock the task waiting for connection.
*@param arg: not used
*@param event_base: the base of the event, in this case it will be IP_EVENT
*@param event_id: the id of the event, in this case it will be IP_EVENT_STA_GOT_IP
*@param event_data: the data of the event, in this case it will be a pointer to an ip_event_got_ip_t structure that contains the IP address,
 netmask and gateway assigned to the station.
*/
static void ip_event_handler(void *arg,
                             esp_event_base_t event_base,
                             int32_t event_id,
                             void *event_data);

/************************* function definitions ******************************/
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
esp_err_t esp_wifi_sta_init(void)
{
    wifi_events = xEventGroupCreate();

    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    esp_netif_create_default_wifi_sta();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    wifi_config_t wifi_config = {
        .sta = {
            .ssid = ROUTER_SSID,
            .password = PASSWORD,
            .threshold.authmode = WIFI_AUTH_WPA2_PSK,
        },
    };

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));

    ESP_ERROR_CHECK(esp_event_handler_instance_register(
        WIFI_EVENT, ESP_EVENT_ANY_ID,
        &wifi_event_handler, NULL, NULL));

    ESP_ERROR_CHECK(esp_event_handler_instance_register(
        IP_EVENT, ESP_EVENT_ANY_ID,
        &ip_event_handler, NULL, NULL));

    ESP_ERROR_CHECK(esp_wifi_start());

    EventBits_t bits = xEventGroupWaitBits(
        wifi_events,
        WIFI_CONNECTED | WIFI_FAILED_TO_CONNECT,
        pdFALSE,
        pdFALSE,
        portMAX_DELAY);

    if (bits & WIFI_CONNECTED)
    {
        printf("WiFi Connected\n");
    }
    else
    {
        printf("WiFi Failed\n");
    }

    return ESP_OK;
}

/**
 * @brief Deinitialize WiFi in station mode.
 *
 * This function deinitializes the WiFi driver and frees up any resources allocated for WiFi operation.
 *
 * @return ESP_OK on successful deinitialization, or an appropriate error code on failure.
 */
esp_err_t esp_wifi_sta_deinit(void)
{
    ESP_ERROR_CHECK(esp_wifi_disconnect());
    ESP_ERROR_CHECK(esp_wifi_stop());
    ESP_ERROR_CHECK(esp_wifi_deinit());
    return ESP_OK;
}
/**
 * @brief:this is used to get wifi status
 * @param :none
 * @ret :wifi_status_t
 */
wifi_status_t wifi_sta_get_status()
{
    return wifi_status;
}
/***
 * @brief:this used to connect wifi_sta
 * @para: void
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t esp_wifi_sta_connect()
{
    if (WIFI_CONNECTING == wifi_status || WIFI_CONNECTED == wifi_status)
    {
        return ESP_FAIL;
    }
    else
    {

        return esp_wifi_connect();
    }
}

/**
 * @brief:this used to disconnect the wifi_sta
 * @para: void
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t esp_wifi_sta_disconnect()
{
    if (WIFI_DISCONNECTED == wifi_status)
    {
        return ESP_FAIL;
    }
    else
    {

        return esp_wifi_disconnect();
    }
}
/**
 * @brief:this used to register a callback function to be called when the wifi_sta is connected
 * @para: pointer to function
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t on_connnect(void (*fun)(void))
{
    if (NULL == fun)
    {
        return ESP_FAIL;
    }
    else
    {
        on_connect_handler = fun;
        return ESP_OK;
    }
}

/**
 * @brief:this used to register a callback function to be called when the wifi_sta is disconnected
 * @para: pointer to function
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t on_disconnect(void (*fun)(void))
{
    if (NULL == fun)
    {
        return ESP_FAIL;
    }
    else
    {
        on_disconnect_handler = fun;
        return ESP_OK;
    }
}

/**
 * @brief:this used to register a callback function to be called when the wifi_sta connection is failed
 * @para: pointer to function
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t on_connection_failed(void (*fun)(void))
{
    if (NULL == fun)
    {
        return ESP_FAIL;
    }
    else
    {
        on_connection_failed_handler = fun;
        return ESP_OK;
    }
}

/************************* static functtion definitions  ******************************/

/*
 * @brief Handle WiFi events.
 *
 * This function is called when a WiFi event occurs.
 *
 * @param arg A pointer to the argument passed to the event handler.
 * @param event_base The base of the event.
 * @param event_id The ID of the event.
 * @param event_data A pointer to the data associated with the event.
 */
static void wifi_event_handler(void *arg,
                               esp_event_base_t event_base,
                               int32_t event_id,
                               void *event_data)
{
    if (event_id == WIFI_EVENT_STA_START)
    {
        wifi_status = WIFI_CONNECTING;
        esp_wifi_connect();
    }
    else if (event_id == WIFI_EVENT_STA_DISCONNECTED)
    {
        wifi_status = WIFI_DISCONNECTED;
        if (on_disconnect_handler)
        {
            on_disconnect_handler();
        }
        if (retry_counter < MAX_RETRY)
        {
            esp_wifi_connect();
            retry_counter++;
        }
        else
        {
            if (on_connection_failed_handler)
            {
                on_connect_handler();
            }
            xEventGroupSetBits(wifi_events, WIFI_FAILED_TO_CONNECT);
        }
    }
}

/*
*@breif :ip event handler, it will be called when the station gets an IP address from the router, it will set the WIFI_CONNECTED bit in the wifi_events event group to unblock the task waiting for connection.
*@param arg: not used
*@param event_base: the base of the event, in this case it will be IP_EVENT
*@param event_id: the id of the event, in this case it will be IP_EVENT_STA_GOT_IP
*@param event_data: the data of the event, in this case it will be a pointer to an ip_event_got_ip_t structure that contains the IP address,
 netmask and gateway assigned to the station.
*/
static void ip_event_handler(void *arg,
                             esp_event_base_t event_base,
                             int32_t event_id,
                             void *event_data)
{
    if (event_id == IP_EVENT_STA_GOT_IP)
    {
        retry_counter = 0;
        wifi_status = WIFI_CONNECTED;
        if (on_connect_handler)
        {
            on_connect_handler();
        }
        xEventGroupSetBits(wifi_events, WIFI_CONNECTED);
    }
}