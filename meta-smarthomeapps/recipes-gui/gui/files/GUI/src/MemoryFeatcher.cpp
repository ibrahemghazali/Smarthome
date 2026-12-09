
/**
    * this is the source for MemoryFeatcher
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "MemoryFeatcher.hpp"

/**
    * @breif: this function fetch the data from the shared memory
    * @param: none
    * @return: nlohmann::json object containing the data, if the data is not valid json, it will return empty string
*/
nlohmann::json MemoryFeatcher::FetchData() 
{
    nlohmann::json data;
    std::string data_str;
    sem->Wait();
    storage->Get(data_str);
    sem->Post();
    try
    {
        data=nlohmann::json::parse(data_str);
    }
    catch(...)
    {
        return "";
    }
    return data;
}