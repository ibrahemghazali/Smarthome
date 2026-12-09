
/**
    * this is the source for RoomManager
    * @breif:
    * @author: Ibraheem Tarek
*/
#include "IRoomCmdSender.hpp"
/**
    * @breif: this to add room command sender to the map
    * @param room_name: the name of the room
    * @param room: the room command sender to add
    * @return: void
*/
template<typename T>
void RoomManager<T>::AddRoomCmdSender(std::string room_name,std::shared_ptr<IRoomCmdSender<T>> room)
{
    room_cmd_senders[room_name] = room;
}


/**
 * @brief: Get the Room Command Sender object for a given room name.
 * @param room_name: The name of the room for which to retrieve the command sender.
 * @ret:A shared pointer to the IRoomCmdSender object associated with the specified room name.
 */
template<typename T>
std::shared_ptr<IRoomCmdSender<T>> RoomManager<T>::GetRoomCmdSender(std::string room_name)
{
    auto it=this->room_cmd_senders.find(room_name);
    if(it==room_cmd_senders.end())
    {
        return nullptr;
    }
    else
    {
        return it->second;
    }
}