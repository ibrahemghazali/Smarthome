
/***
    * this is IListener
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "common.hpp"
template <typename T>
class IListener 
{
    private:
    public:
    IListener()=default;
    virtual void listen()=0;
    virtual  RetStatus OnData(T data) = 0;
    ~IListener()=default;
};

