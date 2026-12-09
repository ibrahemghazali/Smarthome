
/***
    * this is ICommandIdGetter
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "common.hpp"
#include <string>
template<typename T>
class ICommandIdGetter
{
    private:
    public:
    ICommandIdGetter()=default;
    virtual T GetCommandId(std::string command_id)=0;
    virtual std::string GetCommand(T command_id)=0;
    ~ICommandIdGetter()=default;
};

