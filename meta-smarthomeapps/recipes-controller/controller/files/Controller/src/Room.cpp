
/**
    * this is the source for Room
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "Room.hpp"

/**
    * @breif: constructor for Room
    * @param: string name of the room 
*/
Room::Room(std::string name) : name(name), status(RoomStatus::DISCONNECTED)
{

}
/**
    * @breif:to Get Room Name 
    * @param: none 
    * @ret: string name of the room 
*/

std::string Room::GetRoomName() 
{
    return name;
}

/**
    * @breif: Get the room status 
    * @param: none
    * @ret: RoomStatus the status of the room
*/

RoomStatus Room::GetRoomStatus()
{
    return status;
}

/**
    * @breif: Set the room status
    * @param: RoomStatus the status of the room
    * @ret: none
*/
void Room::SetRoomStatus(RoomStatus status)
{
    this->status = status;
}