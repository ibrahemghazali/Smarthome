#include "SmartHomeMqttClient.hpp"

/**
 * @brief  plain TCP constructor
 * @param  uri       full broker uri
 * @param  clientId  unique client id
 */
SmartHomeMqttClient::SmartHomeMqttClient(const std::string& uri, const std::string& clientId,std::shared_ptr<IRouter> router)
    : IMqttClient(uri, clientId),router(router)
{
}

/**
 * @brief  TLS constructor
 * @param  uri       full broker uri
 * @param  clientId  unique client id
 * @param  certs     certificate paths
 */
SmartHomeMqttClient::SmartHomeMqttClient(const std::string& uri, const std::string& clientId,
                                         const CertificationsPath& certs,std::shared_ptr<IRouter> router)
    : IMqttClient(uri, clientId, certs),router(router)
{
}

/**
 * @brief destructor, stops callbacks before this object dies
 */
SmartHomeMqttClient::~SmartHomeMqttClient()
{
    disconnect();
}

/**
 * @brief  connection (re)established (subscriptions are restored by the base class)
 * @param  cause  reason string
 * @return void
 */
void SmartHomeMqttClient::connected(const std::string& cause)
{
    std::cout<<"Connected to the broker, cause: "<<cause<<std::endl;
}

/**
 * @brief  connection lost, paho reconnects automatically
 * @param  cause  reason string
 * @return void
 */
void SmartHomeMqttClient::connection_lost(const std::string& cause)
{
    std::cout<<"No connection to the broker, cause: "<<cause<<std::endl;
}

/**
 * @brief  message received. Runs on paho's network thread, so only
 *         route/enqueue here, no heavy work.
 * @param  msg  the received message
 * @return void
 */
void SmartHomeMqttClient::message_arrived(mqtt::const_message_ptr msg)
{
    std::cout<<"topic is :"<<msg->get_topic()<<"\nmessage is "<<msg<<std::endl;
    this->router->route(msg->get_topic(), msg->to_string());
}