
/**
    * this is the source for RoomObserver
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "RoomObserver.hpp"

/**
    * @breif: 
*/
RetStatus RoomObserver::OnDataChange(nlohmann::json data) 
{
    if(this->data_saver==nullptr)
    {
        return RetStatus::FAILURE;
    }
    else
    {
        this->data_saver->UpdateData(data);
    }
    return RetStatus::SUCCESS;  
}
RetStatus RoomObserver::OnStateConnected() 
{
    if(this->room!=nullptr&& this->data_saver!=nullptr)
    {
        this->room->SetRoomStatus(RoomStatus::CONNECTED);
        nlohmann::json data;
        data["status"] = static_cast<uint8_t>(RoomStatus::CONNECTED);
        return this->OnDataChange(data);
    }
    else
    {
        return RetStatus::FAILURE;
    }
}
RetStatus RoomObserver::OnStateDisconnected() 
{
    if(this->room!=nullptr&& this->data_saver!=nullptr)
    {
        this->room->SetRoomStatus(RoomStatus::DISCONNECTED);
        nlohmann::json data;
        data["status"] = static_cast<uint8_t>(RoomStatus::DISCONNECTED);
        return this->OnDataChange(data);
    }
    else
    {
        return RetStatus::FAILURE;
    }
}