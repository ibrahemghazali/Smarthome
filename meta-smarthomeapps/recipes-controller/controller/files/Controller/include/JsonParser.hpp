
/***
    * this is JsonParser
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IParser.hpp"
#include "IQueue.hpp"
#include "ProcessParser.hpp"
#include <memory>
#include "common.hpp"
class JsonParser :public ProcessParser<std::string>
{
    private:
    std::shared_ptr<IQueue<json_map>> QueuePtr;
    std::string QueueName;
    public:
    JsonParser(std::shared_ptr<IQueue<json_map>> queuePtr) : QueuePtr(queuePtr) {}
    virtual void SetQueueName(const std::string& queueName) override;
    virtual RetStatus parse(std::string data) override;
    ~JsonParser()=default;
};

