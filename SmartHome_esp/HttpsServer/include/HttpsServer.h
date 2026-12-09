#ifndef __HTTPS_SERVER_H__
#define __HTTPS_SERVER_H__
/*****************************************
 *@breif: this is HttpsServer for
 *@Author: Ibraheem El-Ghazali
 * created at Wed Nov 18 01:45:23 AM EET 2026
 ***************************************/

/***********************SECTION:Includes************************/
#include <unistd.h>
#include <esp_event.h>
#include <esp_log.h>
#include <sys/param.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include <esp_system.h>

#include <esp_https_server.h>
#include "esp_tls.h"

/***********************SECTION:macro definitions****************/

/***********************SECTION:macro functions****************/

/***********************SECTION:type definitions****************/
typedef struct HttpsServer HttpsServer_t;
struct HttpsServer
{
    int port;

    void (*on_connection)(HttpsServer_t *server);
    void (*on_start)(HttpsServer_t *server);
    void (*on_stop)(HttpsServer_t *server);
    void (*on_disconnection)(HttpsServer_t *server);
    void (*on_data)(HttpsServer_t *server);
    void (*on_error)(HttpsServer_t *server);
    void (*on_sent)(HttpsServer_t *server);

    httpd_handle_t server;
    httpd_ssl_config_t config;
};
/***********************SECTION:function delclerations****************/

/***
 * @brief:this used to init the HttpsServer
 * @para: a pointer to HttpsServer_t
 * @ret: ESP_OK on success, or ESP_FAIL on failureK
 ***/
esp_err_t HttpsServer_init(HttpsServer_t *HttpsServer_obj);

/***
 * @brief:this used to start the HttpsServer
 * @para: a pointer to HttpsServer_t
 * @ret: ESP_OK on success, or ESP_FAIL on failureK
 ***/
esp_err_t HttpsServer_start(HttpsServer_t *HttpsServer_obj);

/***
 * @brief:this used to stop the HttpsServer
 * @para: a pointer to HttpsServer_t
 * @ret: ESP_OK on success, or ESP_FAIL on failureK
 ***/
esp_err_t HttpsServer_stop(HttpsServer_t *HttpsServer_obj);

/***
 * @brief:this used to register a URI handler for the HttpsServer
 * @para: a pointer to HttpsServer_t
 * @ret: ESP_OK on success, or ESP_FAIL on failureK
 ***/
esp_err_t HttpsServerRegisterUriHandler(HttpsServer_t *HttpsServer_obj, const char *uri, httpd_method_t method, esp_err_t (*handler)(httpd_req_t *r));
#endif /*__HTTPS_SERVER_H__*/
