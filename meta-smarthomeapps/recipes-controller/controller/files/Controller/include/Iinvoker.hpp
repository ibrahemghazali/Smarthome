
/***
    * this is Iinvoker
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "common.hpp"
class Iinvoker
{
    private:
    public:
    Iinvoker()=default;
    virtual RetStatus invoke(json context)=0;
    ~Iinvoker()=default;
};

