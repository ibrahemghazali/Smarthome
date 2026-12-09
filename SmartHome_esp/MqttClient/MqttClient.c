
/*****************************************
 *@breif: this is source MqttClient for
 *@Author: Ibraheem El-Ghazali
 * created at
 ***************************************/

/***********************SECTION:Includes************************/
#include "MqttClient.h"
/***********************SECTION:macro definitions****************/

/***********************SECTION:macro functions****************/

/***********************SECTION:static functions decleration****************/
static void mqtt_event_handler(void *arg,
                               esp_event_base_t event_base,
                               int32_t event_id,
                               void *event_data);
/***********************SECTION:function delclerations****************/

/***
 * @brief:this used to init the MqttClient
 * @para: a pointer to MqttClient_t
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t MqttClient_init(MqttClient_t *MqttClient_obj)
{
    if (MqttClient_obj == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    MqttClient_obj->client =
        esp_mqtt_client_init(&MqttClient_obj->mqtt_cfg);

    if (MqttClient_obj->client == NULL)
    {
        return ESP_FAIL;
    }

    return esp_mqtt_client_register_event(
        MqttClient_obj->client,
        ESP_EVENT_ANY_ID,
        mqtt_event_handler,
        MqttClient_obj);
}

/***
 * @brief:this used to connect the MqttClient to the broker
 * @para: a pointer to MqttClient_t
 * @ret: ESP_OK on success, or ESP_FAIL on failureK
 ***/
esp_err_t MqttClient_connect(MqttClient_t *MqttClient_obj)
{
    if (MqttClient_obj == NULL || MqttClient_obj->client == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    return esp_mqtt_client_start(MqttClient_obj->client);
}

/***
 * @brief:this used to disconnect the MqttClient from the broker
 * @para: a pointer to MqttClient_t
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t MqttClient_disconnect(MqttClient_t *MqttClient_obj)
{
    if (MqttClient_obj == NULL)
    {
        return ESP_FAIL;
    }
    else
    {
        // disconnect the client from thte broker
        return esp_mqtt_client_disconnect(MqttClient_obj->client);
    }
}

/***
 * @brief:this used to make the client subscribe to a topic
 * @para: a pointer to MqttClient_t
 * @param:topic to subscribe too
 * @param:qos level
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t MqttClient_subscribe(MqttClient_t *MqttClient_obj, const char *topic, uint8_t qos)
{
    if (MqttClient_obj == NULL || topic == NULL)
    {
        return ESP_FAIL;
    }
    else
    {
        return esp_mqtt_client_subscribe(MqttClient_obj->client, topic, qos);
    }
}

/***
 * @brief:this used to make the client unsubscribe from a topic
 * @para: a pointer to MqttClient_t
 * @param:topic to unsubscribe from
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t MqttClient_unsubscribe(MqttClient_t *MqttClient_obj, const char *topic)
{
    if (MqttClient_obj == NULL || topic == NULL)
    {
        return ESP_FAIL;
    }
    else
    {
        return esp_mqtt_client_unsubscribe(MqttClient_obj->client, topic);
    }
}

/***
 * @brief:this used to publish a message on a topic
 * @para: a pointer to MqttClient_t
 * @param: topic to publish on
 * @param: data to publish
 * @ret: ESP_OK on success, or ESP_FAIL on failure
 ***/
esp_err_t MqttClient_publish(MqttClient_t *MqttClient_obj, const char *topic, const char *data, uint8_t size, uint8_t qos, bool retain)
{
    if (MqttClient_obj == NULL || topic == NULL || data == NULL)
    {
        return ESP_FAIL;
    }
    else
    {
        return esp_mqtt_client_publish(MqttClient_obj->client, topic, data, size, qos, retain);
    }
}

/***********************SECTION:static functions definitaion****************/

static void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data)
{
    MqttClient_t *client = (MqttClient_t *)handler_args;
    esp_mqtt_event_handle_t event = event_data;

    switch ((esp_mqtt_event_id_t)event_id)
    {
    case MQTT_EVENT_CONNECTED:
        if (client->on_connection != NULL)
        {
            client->on_connection(client);
        }
        printf("connected\n");
        break;

    case MQTT_EVENT_DISCONNECTED:
        if (client->on_disconnection != NULL)
        {
            client->on_disconnection(client);
        }
        break;

    case MQTT_EVENT_SUBSCRIBED:
        if (client->on_subscribe != NULL)
        {
            client->on_subscribe(client);
        }
        break;

    case MQTT_EVENT_UNSUBSCRIBED:
        if (client->on_unsubscribe != NULL)
        {
            client->on_unsubscribe(client);
        }
        break;

    case MQTT_EVENT_PUBLISHED:
        if (client->on_publish != NULL)
        {
            client->on_publish(client);
        }
        break;

    case MQTT_EVENT_DATA:
        printf("TOPIC=%.*s\r\n", event->topic_len, event->topic);
        printf("DATA=%.*s\r\n", event->data_len, event->data);
        if (client->on_message != NULL)
        {
            MqttMessage_t msg;
            msg.topic_len = event->topic_len;
            msg.topic = event->topic;
            msg.data_len = event->data_len;
            msg.data = event->data;
            client->on_message(client, msg);
        }
        break;

    default:
        break;
    }
}