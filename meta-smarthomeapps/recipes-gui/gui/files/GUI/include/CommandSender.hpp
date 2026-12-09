
/***
    * this is CommandSender
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IQueue.hpp"
#include<string>
#include <memory>
#include "common.hpp"
#include "ICommandSender.hpp"
class CommandSender :public ICommandSender
{
    private:
    std::shared_ptr<IQueue<std::string>> command_queue;
    std::string room_name;
    public:
    CommandSender(std::shared_ptr<IQueue<std::string>> command_queue,const std::string & room_name)
    :command_queue(command_queue),room_name(room_name){};
    virtual RetStatus SendCommand(const std::string &command)override;
    virtual RetStatus SendCommand(const std::string & command,const nlohmann::json & payload)override;
    ~CommandSender()=default;
};

