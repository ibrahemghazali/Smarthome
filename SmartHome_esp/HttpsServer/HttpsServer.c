
/*****************************************
 *@breif: this is source HttpsServer for
 *@Author: Ibraheem El-Ghazali
 * created at
 ***************************************/

/***********************SECTION:Includes************************/
#include "HttpsServer.h"
#include <stdio.h>

/***********************SECTION:macro definitions****************/

#define HTTPS_SERVER_DEFAULT_PORT 443
/***********************SECTION:macro functions****************/

/***********************SECTION:variables****************/
extern const uint8_t servercert_pem_start[] asm("_binary_servercert_pem_start");

extern const uint8_t servercert_pem_end[] asm("_binary_servercert_pem_end");

extern const uint8_t prvtkey_pem_start[] asm("_binary_prvtkey_pem_start");

extern const uint8_t prvtkey_pem_end[] asm("_binary_prvtkey_pem_end");

/***********************SECTION:static function definitions****************/
static void event_handler(void *arg, esp_event_base_t event_base,
                          int32_t event_id, void *event_data)
{
    HttpsServer_t *HttpsServer_obj = (HttpsServer_t *)arg;
    if (event_base == ESP_HTTP_SERVER_EVENT)
    {
        switch (event_id)
        {
        case HTTPS_SERVER_EVENT_START:
            if (HttpsServer_obj->on_start)
            {
                HttpsServer_obj->on_start(HttpsServer_obj);
            }

            ESP_LOGI("HTTPS", "New connection established");

            break;
        case HTTPS_SERVER_EVENT_ON_CONNECTED:
            if (HttpsServer_obj->on_connection)
            {
                HttpsServer_obj->on_connection(HttpsServer_obj);
            }
            ESP_LOGI("HTTPS", "Connection closed");
            break;
        case HTTPS_SERVER_EVENT_ON_DATA:
            if (HttpsServer_obj->on_data)
            {
                HttpsServer_obj->on_data(HttpsServer_obj);
            }
            ESP_LOGI("HTTPS", "Data received");
            break;
        case HTTPS_SERVER_EVENT_SENT_DATA:
            if (HttpsServer_obj->on_sent)
            {
                HttpsServer_obj->on_sent(HttpsServer_obj);
            }
            ESP_LOGE("HTTPS", "Error occurred");
            break;
        case HTTPS_SERVER_EVENT_DISCONNECTED:
            if (HttpsServer_obj->on_disconnection)
            {
                HttpsServer_obj->on_disconnection(HttpsServer_obj);
            }
            ESP_LOGI("HTTPS", "Connection disconnected");
            break;
        case HTTPS_SERVER_EVENT_STOP:
            if (HttpsServer_obj->on_stop)
            {
                HttpsServer_obj->on_stop(HttpsServer_obj);
            }
            ESP_LOGI("HTTPS", "Server stopped");
            break;
        default:
            ESP_LOGW("HTTPS", "Unknown event: %d", event_id);
            break;
        }
    }
}
/***********************SECTION:function definitions****************/

/***
 * @brief:this used to init the HttpsServer
 * @para: a pointer to HttpsServer_t
 * @ret: ESP_OK on success, or ESP_FAIL on failureK
 ***/
esp_err_t HttpsServer_init(HttpsServer_t *HttpsServer_obj)
{
    /* Validate pointer */
    if (HttpsServer_obj == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    /* Set default port if not specified */
    if (HttpsServer_obj->port == 0)
    {
        HttpsServer_obj->port = HTTPS_SERVER_DEFAULT_PORT;
    }

    if (HttpsServer_obj->port < 1 || HttpsServer_obj->port > 65535)
    {
        return ESP_ERR_INVALID_ARG;
    }

    /* Initialize HTTPS server configuration */
    httpd_ssl_config_t config = HTTPD_SSL_CONFIG_DEFAULT();

    HttpsServer_obj->config = config;

    /* Configure server port */
    HttpsServer_obj->config.httpd.server_port =
        (uint16_t)HttpsServer_obj->port;

    /* Configure server certificate */
    HttpsServer_obj->config.servercert = servercert_pem_start;

    HttpsServer_obj->config.servercert_len =
        servercert_pem_end - servercert_pem_start;

    /* Configure private key */
    HttpsServer_obj->config.prvtkey_pem = prvtkey_pem_start;

    HttpsServer_obj->config.prvtkey_len =
        prvtkey_pem_end - prvtkey_pem_start;
    ESP_ERROR_CHECK(esp_event_handler_register(ESP_HTTP_SERVER_EVENT, ESP_EVENT_ANY_ID, &event_handler, HttpsServer_obj));
    /* Initialize server handle */
    HttpsServer_obj->server = NULL;

    return ESP_OK;
}

/***
 * @brief:this used to start the HttpsServer
 * @para: a pointer to HttpsServer_t
 * @ret: ESP_OK on success, or ESP_FAIL on failureK
 ***/
esp_err_t HttpsServer_start(HttpsServer_t *HttpsServer_obj)
{
    if (HttpsServer_obj == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    /* Check if server is already running */
    if (HttpsServer_obj->server != NULL)
    {
        ESP_LOGW("HTTPS", "Server is already running");
        return ESP_OK;
    }

    /* Start HTTPS server */
    esp_err_t ret = httpd_ssl_start(
        &HttpsServer_obj->server,
        &HttpsServer_obj->config);

    if (ret != ESP_OK)
    {
        ESP_LOGE("HTTPS", "Failed to start HTTPS server: %s",
                 esp_err_to_name(ret));

        HttpsServer_obj->server = NULL;
        return ret;
    }

    ESP_LOGI("HTTPS", "HTTPS server started on port %d",
             HttpsServer_obj->port);

    return ESP_OK;
}
/***
 * @brief:this used to stop the HttpsServer
 * @para: a pointer to HttpsServer_t
 * @ret: ESP_OK on success, or ESP_FAIL on failureK
 ***/
esp_err_t HttpsServer_stop(HttpsServer_t *HttpsServer_obj)
{
    if (HttpsServer_obj == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    /* Check if server is already stopped */
    if (HttpsServer_obj->server == NULL)
    {
        ESP_LOGW("HTTPS", "Server is not running");
        return ESP_OK;
    }

    /* Stop HTTPS server */
    esp_err_t ret = httpd_ssl_stop(HttpsServer_obj->server);

    if (ret != ESP_OK)
    {
        ESP_LOGE("HTTPS", "Failed to stop HTTPS server: %s",
                 esp_err_to_name(ret));

        return ret;
    }

    /* Clear server handle */
    HttpsServer_obj->server = NULL;

    ESP_LOGI("HTTPS", "HTTPS server stopped");

    return ESP_OK;
}

/***
 * @brief:this used to register a URI handler for the HttpsServer
 * @para: a pointer to HttpsServer_t
 * @ret: ESP_OK on success, or ESP_FAIL on failureK
 ***/
esp_err_t HttpsServerRegisterUriHandler(HttpsServer_t *HttpsServer_obj, const char *uri, httpd_method_t method, esp_err_t (*handler)(httpd_req_t *r))
{
    if (HttpsServer_obj == NULL || uri == NULL || handler == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    /* Check if server is running */
    if (HttpsServer_obj->server == NULL)
    {
        ESP_LOGE("HTTPS", "Server is not running. Cannot register URI handler.");
        return ESP_ERR_INVALID_STATE;
    }

    /* Create URI handler structure */
    httpd_uri_t uri_handler = {
        .uri = uri,
        .method = method,
        .handler = handler};

    /* Register URI handler */
    esp_err_t ret = httpd_register_uri_handler(HttpsServer_obj->server, &uri_handler);

    if (ret != ESP_OK)
    {
        ESP_LOGE("HTTPS", "Failed to register URI handler: %s",
                 esp_err_to_name(ret));
        return ret;
    }

    ESP_LOGI("HTTPS", "URI handler registered for %s", uri);

    return ESP_OK;
}
