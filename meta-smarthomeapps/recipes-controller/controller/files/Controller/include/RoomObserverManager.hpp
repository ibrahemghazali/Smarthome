
/***
    * this is RoomObserverManager
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IRoomObserver.hpp"
#include "IRoom.hpp"
class RoomObserverManager
{
    private:
    std::map<std::shared_ptr<IRoom>,std::shared_ptr<IRoomObserver<nlohmann::json>>> observers;
    public:
    RoomObserverManager()=default;
    RetStatus AddObserver(std::shared_ptr<IRoomObserver<nlohmann::json>> observer, std::shared_ptr<IRoom> room);
    RetStatus RemoveObserver(std::shared_ptr<IRoomObserver<nlohmann::json>>, std::shared_ptr<IRoom> room);
    std::shared_ptr<IRoomObserver<nlohmann::json>> GetObserver(std::shared_ptr<IRoom> room);
    std::shared_ptr<IRoomObserver<nlohmann::json>> GetObserver(const std::string & RoomName);
    ~RoomObserverManager()=default;
};

