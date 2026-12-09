
/***
    * this is TurnOnCommand
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "ICommand.hpp"
#include <vector>
#include "RoomManager.hpp"
using Cmd_t =std::vector<uint8_t>;
class TurnOnCommand : public ICommand<COMMAND_ID>
{
    private:
    std::shared_ptr<RoomManager<Cmd_t>> room_manager;
    public:
    TurnOnCommand(std::shared_ptr<RoomManager<Cmd_t>> room_manager):room_manager(room_manager){}
    virtual RetStatus execute(const CommandContext &context) override;
    ~TurnOnCommand()=default;
};

