#pragma once

#include <mqtt/async_client.h>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

struct CertificationsPath
{
    std::string ca_path;
    std::string cert_path;
    std::string key_path;
};

class IMqttClient : public mqtt::callback
{
    private:
    void ResubscribeAll();

    std::string        m_uri;
    std::string        m_clientId;
    CertificationsPath m_certs;
    bool               m_useTls;
    mqtt::async_client m_client;

    std::mutex                               m_subMutex;
    std::vector<std::pair<std::string, int>> m_subscriptions;

    public:
    IMqttClient(const std::string& uri, const std::string& clientId);
    IMqttClient(const std::string& uri, const std::string& clientId, const CertificationsPath& certs);
    virtual ~IMqttClient();

    IMqttClient(const IMqttClient&) = delete;
    IMqttClient& operator=(const IMqttClient&) = delete;

    void connect();
    void disconnect();
    void publish(const std::string& topic, const std::string& message,
                 int qos = 1, bool retained = false);
    void publish(const std::string& topic, const std::vector<uint8_t>& payload,
                 int qos = 1, bool retained = false);
    void subscribe(const std::string& topic, int qos = 1);

    void connected(const std::string& cause) override = 0;
    void connection_lost(const std::string& cause) override = 0;
    void message_arrived(mqtt::const_message_ptr msg) override = 0;


};

