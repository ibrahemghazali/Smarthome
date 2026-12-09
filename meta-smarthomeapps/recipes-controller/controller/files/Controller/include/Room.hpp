
/***
    * this is Room
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IRoom.hpp"
class Room : public IRoom
{
    private:
    std::string name;
    RoomStatus status;
    public:
    Room(std::string name);
    virtual std::string GetRoomName() override;
    virtual RoomStatus GetRoomStatus() override;
    virtual void SetRoomStatus(RoomStatus status) override;
    ~Room()=default;
};

