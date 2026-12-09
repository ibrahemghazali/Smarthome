
/**
    * this is the source for RoomDataSaver
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "RoomDataSaver.hpp"
#include <mutex>

/**
    * @breif: default constructor for RoomDataSaver
*/
RoomDataSaver::RoomDataSaver(std::shared_ptr<IRoom>room, std::unique_ptr<PosixSem> sem, std::unique_ptr<IStorage<std::string>> storage)
    : room(room), sem(std::move(sem)), storage(std::move(storage))
{
}

RetStatus RoomDataSaver::UpdateData(nlohmann::json data)
{
    if (sem == nullptr || storage == nullptr || !data.is_object())
    {

        return RetStatus::FAILURE;
    }
    else
    {
        std::unique_lock<std::mutex> lock(mtx);      
        bool locked = false;
        try
        {
            nlohmann::json next = this->data;       
            next.merge_patch(data);
            std::string text = next.dump();

            if (RetStatus::SUCCESS != sem->Wait())
            {

                return RetStatus::FAILURE;
            }
            locked=true;
            RetStatus status = storage->Store(text);
            sem->Post();
            locked = false;

            if (RetStatus::SUCCESS == status)
                this->data = std::move(next);     
            return status;
        }
        catch (...)
        {
            if (locked)
                sem->Post();
            return RetStatus::FAILURE;
        }
    }

}
nlohmann::json RoomDataSaver::GetData()
{
    std::unique_lock<std::mutex>lock(mtx);
    return this->data;
}
RoomDataSaver::~RoomDataSaver()
{

}