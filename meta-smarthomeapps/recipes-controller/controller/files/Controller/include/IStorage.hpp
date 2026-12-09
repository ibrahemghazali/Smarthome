
/***
    * this is IStorage
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "common.hpp"
template <typename T>
class IStorage
{
    private:
    public:
    IStorage()=default;
    virtual RetStatus Store(const T & data)=0;
    virtual RetStatus Get(T & data)=0;
    ~IStorage()=default;
};

