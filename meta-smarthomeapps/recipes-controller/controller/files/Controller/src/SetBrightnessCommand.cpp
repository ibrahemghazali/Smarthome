
/**
    * this is the source for SetBrightnessCommand
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "SetBrightnessCommand.hpp"
#include <cstddef>
#include <iostream>
/**
    * @breif: this used to turn on command on room 
    * @param:json that contains room and command name 
    * @ret:RetStatus that indicates if the command executed successfully or not
*/
RetStatus SetBrightnessCommand::execute(const CommandContext& ctx)
{
    std::cout<<"Room: "<<ctx.roomName<<std::endl;
    if (!ctx.payload.contains("brightness") || !ctx.payload["brightness"].is_number_integer()||this->room_manager==nullptr)
        return RetStatus::FAILURE;
    std::cout<<ctx.payload.dump()<<std::endl;
    auto room_cmd_sender = this->room_manager->GetRoomCmdSender(ctx.roomName);
    if(room_cmd_sender==nullptr)
    {
        return RetStatus::FAILURE;
    }
    
    int brightness = ctx.payload["brightness"].get<int>();   
    if (brightness < 0 || brightness > 255)
        return RetStatus::FAILURE;

    uint8_t led_number = static_cast<uint8_t>(ctx.payload["led_number"].get<int>());
    std::vector<uint8_t> cmd = {
        static_cast<uint8_t>(ctx.executorId),
        static_cast<uint8_t>(COMMAND_ID::SET_LIGHT_BRIGHTNESS),
        led_number,
        static_cast<uint8_t>(brightness)
    };
    std::cout<<"EXECUTING"<<std::endl;
    return room_cmd_sender->SendCmd(cmd);
}   