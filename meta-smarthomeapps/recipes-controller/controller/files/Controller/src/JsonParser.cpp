
/**
    * this is the source for JsonParser
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "JsonParser.hpp"
#include "common.hpp"

/**
    * @breif: parse the data into queue 
    * @param: data to be parsed
    * @return: RetStatus::SUCCESS if the data is parsed successfully, RetStatus::FAILURE otherwise
*/

RetStatus JsonParser::parse(std::string data)
{
    nlohmann::json json_data;

    try
    {
        json_data = nlohmann::json::parse(data);
    }
    catch (const nlohmann::json::parse_error&)
    {
        return RetStatus::FAILURE;
    }

    if (!json_data.is_object())
        return RetStatus::FAILURE;

    json_map result;

    for (auto it = json_data.begin(); it != json_data.end(); ++it)
        result.emplace(it.key(), it.value());

    result.emplace("QueueName", this->QueueName);
    this->QueuePtr->Enqueue(result);

    return RetStatus::SUCCESS;
}

/**
    * @breif: parse the data into queue 
    * @param: data to be parsed
    * @return: RetStatus::SUCCESS if the data is parsed successfully, RetStatus::FAILURE otherwise
*/
 void JsonParser::SetQueueName(const std::string& queueName) 
 {
    this->QueueName=queueName;
 }