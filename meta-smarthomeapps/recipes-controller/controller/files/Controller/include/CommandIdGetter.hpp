
/***
    * this is CommandIdGetter
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "ICommandIdGetter.hpp"
#include "common.hpp"
class CommandIdGetter : public ICommandIdGetter<COMMAND_ID>
{
    private:
    std::map<std::string, COMMAND_ID> commandIdMap
    {
        {"LEDON", COMMAND_ID::TURN_ON_LIGHT},
    };
    public:
    CommandIdGetter()=default;
    CommandIdGetter(const std::map<std::string, COMMAND_ID> & commandIdMap)
    :commandIdMap(commandIdMap){}
    virtual COMMAND_ID GetCommandId(std::string command_name) override;
    virtual std::string GetCommand(COMMAND_ID command_id) override;
    ~CommandIdGetter()=default;
};

