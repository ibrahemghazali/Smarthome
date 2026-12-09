
/***
    * this is RoomManager
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IRoomCmdSender.hpp"
template<typename T>
class RoomManager
{
    private:
    std::unordered_map<std::string,std::shared_ptr<IRoomCmdSender<T>>> room_cmd_senders;
    public:
    RoomManager()=default;
    void AddRoomCmdSender(std::string room_name,std::shared_ptr<IRoomCmdSender<T>> room);
    std::shared_ptr<IRoomCmdSender<T>> GetRoomCmdSender(std::string room_name);
    ~RoomManager()=default;
};

#include "RoomManager.tpp"