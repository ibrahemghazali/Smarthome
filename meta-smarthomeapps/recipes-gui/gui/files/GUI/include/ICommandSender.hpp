
/***
    * this is ICommandSender
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "common.hpp"
#include "nlohmann/json.hpp"
class ICommandSender
{
    private:
    public:
    ICommandSender()=default;
    virtual RetStatus SendCommand(const std::string &command)=0;
    virtual RetStatus SendCommand(const std::string & command,const nlohmann::json & payload)=0;
    ~ICommandSender()=default;
};

