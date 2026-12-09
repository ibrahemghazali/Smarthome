
/***
    * this is SetBrightnessCommand
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "ICommand.hpp"
#include "RoomManager.hpp"
#include <vector>
using Cmd_t =std::vector<uint8_t>;
class SetBrightnessCommand : public ICommand<COMMAND_ID>
{
    private:
    std::shared_ptr<RoomManager<Cmd_t>> room_manager;
    public:
    SetBrightnessCommand(std::shared_ptr<RoomManager<Cmd_t>> room_manager):room_manager(room_manager){}
    virtual RetStatus execute(const CommandContext &context) override;
    ~SetBrightnessCommand()=default;
};


