
/**
    * this is the source for DataNotifier
    * @breif:
    * @author: Ibraheem Tarek
*/

#include <thread>
#include "IMemoryFeatcher.hpp"
#include <map>
#include <memory>
#include <IObserver.hpp>
#include <nlohmann/json.hpp>
/**
    * @breif: this compare the last data with the new one 
    * @param:the new data to compare with the last one
    * @ret:void  
*/

template<typename T>
void DataNotifier<T>::compare(nlohmann::json& new_data)
{
    if (new_data == last_data)
        return;                                 

    try
    {
        bool status_changed = new_data.contains("status") &&
                              (!last_data.contains("status") ||
                               new_data["status"] != last_data["status"]);

        if (status_changed)
        {
            auto st = static_cast<RoomStatus>(new_data["status"].get<int>());
            for (auto& entry : observers)
                entry.second->OnConnectionChanged(st);
        }


        for (auto& entry : observers)
        {
            const std::string& key = entry.first;

            if (!new_data.contains(key))
                continue;

            bool changed = status_changed ||
                           !last_data.contains(key) ||
                           new_data[key] != last_data[key];
            if (!changed)
                continue;

            entry.second->OnDataChanged(new_data[key].template get<T>());
        }

        last_data = new_data;                    
    }
    catch (const std::exception& e)
    {  
        std::cout<<"error"<<std::endl;
    }
}

/**
    * @breif:listen to the new data 
    * @param:void 
    * @ret:void  
*/
template<typename T>
void DataNotifier<T>::listen()
{
    std::thread([this]{
        nlohmann::json new_data;
        while(1)
        {
            new_data=memory_featcher->FetchData();
            std::cout<<new_data.dump()<<std::endl;
            compare(new_data);
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }

    }).detach();

    

}