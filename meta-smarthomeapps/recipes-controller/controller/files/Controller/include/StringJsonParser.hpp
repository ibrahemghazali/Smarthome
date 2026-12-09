/***
    * this is JsonStringConverter
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IConverter.hpp"
#include <string>
#include <map>
class StringJsonParser :public IParser<std::string,std::map<std::string,std::string>>
{
    private:
    public:
    StringJsonParser()=default;
    virtual std::string convert(const std::map<std::string,std::string>& obj)override;
    ~StringJsonParser()=default;
};

