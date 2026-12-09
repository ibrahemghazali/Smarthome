/***
    * this is JsonStringConverter
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IConverter.hpp"
#include <string>
#include <map>
class JsonStringConverter :public IConverter<std::map<std::string,std::string>,std::string>
{
    private:
    public:
    JsonStringConverter()=default;
    virtual std::string convert(const std::map<std::string,std::string>& obj)override;
    ~JsonStringConverter()=default;
};
