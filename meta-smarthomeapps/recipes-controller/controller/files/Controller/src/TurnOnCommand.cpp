
/**
    * this is the source for TurnOnCommand
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "TurnOnCommand.hpp"

/**
    * @breif: this used to turn on command on room 
    * @param:json that contains room and command name 
    * @ret:RetStatus that indicates if the command executed successfully or not
*/
RetStatus TurnOnCommand::execute(const CommandContext &context)
{
    if(this->room_manager==nullptr)
    {
        return RetStatus::FAILURE;
    }
    else
    {
        //get the room cmd sender
        auto room_cmd_sender = this->room_manager->GetRoomCmdSender(context.roomName);
        if(room_cmd_sender==nullptr)
        {
            return RetStatus::FAILURE;
        }
        uint8_t Led_number=context.payload["led_number"].get<int>();
        std::vector<uint8_t> cmd={static_cast<uint8_t>(context.executorId),static_cast<uint8_t>(COMMAND_ID::TURN_ON_LIGHT)
        ,static_cast<uint8_t>(Led_number)
        };
        RetStatus status=room_cmd_sender->SendCmd(cmd);
        if(RetStatus::FAILURE==status)
        {
            return RetStatus::FAILURE;
        }
    }
    return RetStatus::SUCCESS;
}   