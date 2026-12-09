#include "IMqttClient.hpp"

#include <algorithm>
#include <chrono>
#include <iostream>

/**
 * @brief  Plain TCP constructor
 * @param  uri       full broker uri (e.g. "tcp://localhost:1883")
 * @param  clientId  unique client id on the broker
 */
IMqttClient::IMqttClient(const std::string& uri, const std::string& clientId)
    : m_uri(uri), m_clientId(clientId), m_certs(), m_useTls(false),
      m_client(uri, clientId)
{
}

/**
 * @brief  TLS constructor
 * @param  uri       full broker uri (e.g. "ssl://broker.local:8883")
 * @param  clientId  unique client id on the broker
 * @param  certs     paths of CA cert, client cert and client key
 */
IMqttClient::IMqttClient(const std::string& uri, const std::string& clientId,
                         const CertificationsPath& certs)
    : m_uri(uri), m_clientId(clientId), m_certs(certs), m_useTls(true),
      m_client(uri, clientId)
{
}

/**
 * @brief destructor, makes sure the connection is closed
 */
IMqttClient::~IMqttClient()
{
    disconnect();
}

/**
 * @brief  connect to the broker and wait for the result.
 *         Auto reconnect is enabled and subscriptions are restored
 *         automatically after every (re)connect.
 * @return void
 */
void IMqttClient::connect()
{
    try
    {
        m_client.set_callback(*this);
        m_client.set_connected_handler([this](const std::string&)
        {
            ResubscribeAll();
        });

        mqtt::connect_options_builder builder;
        builder.clean_session(true)
               .keep_alive_interval(std::chrono::seconds(20))
               .automatic_reconnect(std::chrono::seconds(1), std::chrono::seconds(30));

        if (m_useTls)
        {
            mqtt::ssl_options sslOpts = mqtt::ssl_options_builder()
                                            .trust_store(m_certs.ca_path)
                                            .key_store(m_certs.cert_path)
                                            .private_key(m_certs.key_path)
                                            .enable_server_cert_auth(true)
                                            .finalize();
            builder.ssl(sslOpts);
        }

        m_client.connect(builder.finalize())->wait();
    }
    catch (const mqtt::exception& e)
    {
        std::cout << "mqtt connect error: " << e.what() << std::endl;
    }
}

/**
 * @brief  disconnect from the broker
 * @return void
 */
void IMqttClient::disconnect()
{
    try
    {
        if (m_client.is_connected())
        {
            m_client.disconnect()->wait();
        }
    }
    catch (const mqtt::exception& e)
    {
        std::cout << "mqtt disconnect error: " << e.what() << std::endl;
    }
}

/**
 * @brief  publish a message
 * @param  topic     topic to publish on
 * @param  message   payload
 * @param  qos       quality of service (0, 1 or 2)
 * @param  retained  retain flag
 * @return void
 */
void IMqttClient::publish(const std::string& topic, const std::string& message,
                          int qos, bool retained)
{
    try
    {
        m_client.publish(topic, message.data(), message.size(), qos, retained);
    }
    catch (const mqtt::exception& e)
    {
        std::cout << "mqtt publish error on '" << topic << "': " << e.what() << std::endl;
    }
}
/**
 * @brief  publish a binary payload
 * @param  topic     topic to publish on
 * @param  payload   raw bytes to send (may contain 0x00)
 * @param  qos       quality of service (0, 1 or 2)
 * @param  retained  retain flag
 * @return void
 */
void IMqttClient::publish(const std::string& topic, const std::vector<uint8_t>& payload,
                          int qos, bool retained)
{
    try
    {
        m_client.publish(topic, payload.data(), payload.size(), qos, retained);
    }
    catch (const mqtt::exception& e)
    {
        std::cout << "mqtt publish error on '" << topic << "': " << e.what() << std::endl;
    }
}
/**
 * @brief  remember a subscription and apply it now if already connected.
 *         Can be called before connect().
 * @param  topic  topic filter (wildcards allowed)
 * @param  qos    quality of service (0, 1 or 2)
 * @return void
 */
void IMqttClient::subscribe(const std::string& topic, int qos)
{
    std::lock_guard<std::mutex> lock(m_subMutex);

    auto it = std::find_if(m_subscriptions.begin(), m_subscriptions.end(),
                           [&](const std::pair<std::string, int>& s) { return s.first == topic; });
    if (it == m_subscriptions.end())
    {
        m_subscriptions.emplace_back(topic, qos);
    }

    if (m_client.is_connected())
    {
        try
        {
            m_client.subscribe(topic, qos);  
        }
        catch (const mqtt::exception& e)
        {
            std::cout << "mqtt subscribe error on '" << topic << "': " << e.what() << std::endl;
        }
    }
}


void IMqttClient::ResubscribeAll()
{
    std::lock_guard<std::mutex> lock(m_subMutex);
    for (const auto& s : m_subscriptions)
    {
        try
        {
            m_client.subscribe(s.first, s.second); 
        }
        catch (const mqtt::exception& e)
        {
            std::cout << "mqtt resubscribe error on '" << s.first << "': " << e.what() << std::endl;
        }
    }
}