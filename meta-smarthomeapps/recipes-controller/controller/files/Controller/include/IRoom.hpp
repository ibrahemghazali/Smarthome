
/***
    * this is IRoom
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include <cstdint>
#include <string>
#include <stddef.h>
#include "common.hpp"
class IRoom
{
    private:
    public:
    IRoom()=default;
    virtual std::string GetRoomName()=0;
    virtual RoomStatus GetRoomStatus()=0;
    virtual void SetRoomStatus(RoomStatus status)=0;
    ~IRoom()=default;
};

