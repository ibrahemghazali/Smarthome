
/***
    * this is IRouter
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "common.hpp"
class IRouter
{
    private:
    public:
    IRouter()=default;
    virtual RetStatus route(const std::string & topic, const std::string & message)=0;
    ~IRouter()=default;
};

