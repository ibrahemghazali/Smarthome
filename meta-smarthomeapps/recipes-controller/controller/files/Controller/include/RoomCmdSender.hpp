
/***
    * this is RoomCmdSender
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IRoomCmdSender.hpp"
#include "IMqttClient.hpp"
#include "IRoom.hpp"
class RoomCmdSender :public IRoomCmdSender<std::vector<uint8_t>>
{
    private:
    std::shared_ptr<IMqttClient> client;
    std::shared_ptr<IRoom> room;
    public:
    RoomCmdSender(std::shared_ptr<IMqttClient> client, std::shared_ptr<IRoom> room);
    virtual RetStatus SendCmd(const std::vector<uint8_t> cmd) override;
    ~RoomCmdSender()=default;
};

