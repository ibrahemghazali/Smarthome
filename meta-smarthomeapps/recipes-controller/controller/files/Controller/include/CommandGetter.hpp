#pragma once
#include <map>
#include <memory>
#include <string>
#include "ICommand.hpp"
#include "ICommandGetter.hpp"   

template<typename T>
class CommandGetter : public ICommandGetter<COMMAND_ID>
{
private:
    std::map<std::string, Icommand_t<COMMAND_ID>> command_map;

public:
    CommandGetter() = default;
    explicit CommandGetter(std::map<std::string, Icommand_t<COMMAND_ID>> m)
        : command_map(m) {}

Icommand_t<T> GetCommand(std::string command_name) override
{
    auto it = command_map.find(command_name);
    if (it != command_map.end())
        return it->second;
    return nullptr;
}

    ~CommandGetter() = default;
};