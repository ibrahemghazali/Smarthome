
/**
    * this is the source for RoomObserverManager
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "RoomObserverManager.hpp"

/**
    * @brief: Adds an observer associated with a room.
    * @param: observer The room observer to add.
    * @param: room The room whose observer is being registered.
    * @ret: SUCCESS when the observer is added.
*/
RetStatus RoomObserverManager::AddObserver(std::shared_ptr<IRoomObserver<nlohmann::json>> observer, std::shared_ptr<IRoom> room)
{
    observers[room] = observer;
    return RetStatus::SUCCESS;
}

/**
    * @brief: Removes the observer associated with a room.
    * @param: observer The observer to remove. It is currently unused.
    * @param: room The room whose observer is being removed.
    * @ret: SUCCESS when the observer is removed.
*/
RetStatus RoomObserverManager::RemoveObserver(std::shared_ptr<IRoomObserver<nlohmann::json>>, std::shared_ptr<IRoom> room)
{
    observers.erase(room);
    return RetStatus::SUCCESS;
}

/**
    * @brief: Gets the observer associated with a room.
    * @param: room The room whose observer is requested.
    * @ret: The associated observer, or nullptr when none is registered.
*/
std::shared_ptr<IRoomObserver<nlohmann::json>> RoomObserverManager::GetObserver(std::shared_ptr<IRoom> room)
{
    auto it = observers.find(room);
    if (it != observers.end())
    {
        return it->second;
    }
    return nullptr;
}


/**
    * @brief: Gets the observer associated with a room name.
    * @param: RoomName The name of the room whose observer is requested.
    * @ret: The associated observer, or nullptr when no matching room is found.
*/
std::shared_ptr<IRoomObserver<nlohmann::json>> RoomObserverManager::GetObserver(const std::string & RoomName)
{
    for (const auto & pair : observers)
    {
        if (pair.first->GetRoomName() == RoomName)
        {
            return pair.second;
        }
    }
    return nullptr;
}