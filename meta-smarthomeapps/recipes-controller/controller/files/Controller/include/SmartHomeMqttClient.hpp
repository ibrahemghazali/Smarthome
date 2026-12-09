
#pragma once

#include "IMqttClient.hpp"
#include <string>
#include "IRouter.hpp"
class SmartHomeMqttClient : public IMqttClient
{
    private:
    std::shared_ptr<IRouter> router;
    public:
    SmartHomeMqttClient(const std::string& uri, const std::string& clientId,std::shared_ptr<IRouter> router);
    SmartHomeMqttClient(const std::string& uri, const std::string& clientId, const CertificationsPath& certs
    ,std::shared_ptr<IRouter> router);
    ~SmartHomeMqttClient() override;

    void connected(const std::string& cause) override;
    void connection_lost(const std::string& cause) override;
    void message_arrived(mqtt::const_message_ptr msg) override;
};

