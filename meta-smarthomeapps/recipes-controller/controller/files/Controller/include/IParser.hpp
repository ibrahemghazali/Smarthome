
/***
    * this is IParser
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "common.hpp"
#include "nlohmann/json.hpp"
template <typename T>
class IParser
{
    private:
    public:
    IParser()=default;
    virtual RetStatus parse(T data)=0;
    ~IParser()=default;
};

