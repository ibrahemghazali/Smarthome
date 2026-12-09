
/**
    * this is the source for CommandSender
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "CommandSender.hpp"

/**
    * @breif: used to send command of std::stirng into the queue
    * @param:std::string command
    * @ret:RetStatus to indeicate success or failure
*/
RetStatus CommandSender::SendCommand(const std::string &command)
{
    if(this->command_queue==nullptr)
    {
        return RetStatus::FAILURE;
    }
    else
    {
        QueueRet ret=this->command_queue->Enqueue(command);
        if(ret==QueueRet::FAILURE)
        {
            return RetStatus::FAILURE;
        }
    }
    return RetStatus::SUCCESS;
}



/**
    * @breif: used to send command of std::stirng into the queue
    * @param:std::string command
    * @param:nlohmann::json payload
    * @ret:RetStatus to indeicate success or failure
*/
RetStatus CommandSender::SendCommand(const std::string & command,const nlohmann::json & payload)
{
    if(this->command_queue==nullptr)
    {
        return RetStatus::FAILURE;
    }
    else
    {
        nlohmann::json cmd_json;
        cmd_json["CommandName"]=command;
        cmd_json["room_name"]=payload["room_name"];
        cmd_json["payload"]=payload;
        std::string cmd_str=cmd_json.dump();
        QueueRet ret=this->command_queue->Enqueue(cmd_str);
        if(ret==QueueRet::FAILURE)
        {
            return RetStatus::FAILURE;
        }
    }
    return RetStatus::SUCCESS;
}