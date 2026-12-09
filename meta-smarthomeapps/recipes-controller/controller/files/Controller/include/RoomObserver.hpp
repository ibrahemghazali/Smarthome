
/***
    * this is RoomObserver
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IRoomDataSaver.hpp"
#include "IRoomObserver.hpp"
#include "IRoom.hpp"
class RoomObserver :public IRoomObserver<nlohmann::json>
{
    private:
    std::shared_ptr<IRoomDataSaver<nlohmann::json>> data_saver;
    std::shared_ptr<IRoom> room;
    public:
    RoomObserver(std::shared_ptr<IRoomDataSaver<nlohmann::json>> data_saver, std::shared_ptr<IRoom> room)
    : data_saver(data_saver), room(room)
    {
    };
    virtual RetStatus OnDataChange(nlohmann::json data) override;
    virtual RetStatus OnStateConnected() override;
    virtual RetStatus OnStateDisconnected() override;
    ~RoomObserver()=default;
};

