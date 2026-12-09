
/**
    * this is the source for RoomCmdSender
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "RoomCmdSender.hpp"

/**
    * @breif: default constructor for RoomCmdSender
*/
RoomCmdSender::RoomCmdSender(std::shared_ptr<IMqttClient> client, std::shared_ptr<IRoom> room)
    : client(client), room(room)
{
}

/**
    * @breif: send command for RoomCmdSender
    * @param cmd: the command to send
    * @return: the status of the operation
*/
RetStatus RoomCmdSender::SendCmd(const std::vector<uint8_t> cmd) 
{
    std::string topic ="/"+room->GetRoomName()+"/cmd";
    if(this->room->GetRoomStatus()==RoomStatus::CONNECTED)
    {
        client->publish(topic, cmd);
    }
    return RetStatus::SUCCESS;
}