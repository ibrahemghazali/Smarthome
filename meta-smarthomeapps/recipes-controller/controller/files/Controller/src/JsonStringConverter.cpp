/**
    * this is the source for JsonStringConverter
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "JsonStringConverter.hpp"
#include "nlohmann/json.hpp"
/**
    * @breif: default constructor for JsonStringConverter
*/
std::string JsonStringConverter::convert(const std::map<std::string,std::string>& obj)
{
    nlohmann::json j;
    try
    {
        for(const auto& pair: obj)
        {
            j[pair.first] = pair.second;
        }
        return j.dump();
    }
    catch(const std::exception& e)
    {
        return "";
    }

}