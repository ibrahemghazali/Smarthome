
/***
    * this is DataNotifier
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IMemoryFeatcher.hpp"
#include <map>
#include <memory>
#include <IObserver.hpp>
#include <nlohmann/json.hpp>
template <typename T>
class DataNotifier
{
    private:
    std::shared_ptr<IMemoryFeatcher<nlohmann::json>> memory_featcher;
    std::map<std::string,std::shared_ptr<IObserver<T>>> observers;
    nlohmann::json last_data;
    void compare(nlohmann::json & new_data);
    public:
    DataNotifier(
    std::shared_ptr<IMemoryFeatcher<nlohmann::json>> memory_featcher,std::map<std::string,std::shared_ptr<IObserver<T>>> observers)
    :memory_featcher(memory_featcher),observers(std::move(observers))
    {}
    void listen();

    ~DataNotifier()=default;
};

#include "DataNotifier.tpp"