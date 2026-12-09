
/***
    * this is RoomDataSaver
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IRoom.hpp"
#include "IRoomDataSaver.hpp"
#include "PosixSem.hpp"
#include "IStorage.hpp"
#include <mutex>

class RoomDataSaver :public IRoomDataSaver<nlohmann::json>
{
    private:
    std::shared_ptr<IRoom> room;
    std::unique_ptr<PosixSem> sem;
    std::unique_ptr<IStorage<std::string>> storage;
    std::mutex mtx;
    nlohmann::json data;
    public:
    RoomDataSaver(std::shared_ptr<IRoom>room, std::unique_ptr<PosixSem> sem, std::unique_ptr<IStorage<std::string>> storage);
    virtual RetStatus UpdateData(nlohmann::json data) override;
    virtual nlohmann::json GetData()override;
    ~RoomDataSaver();
};

