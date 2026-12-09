
/***
    * this is IRoomObserver
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "common.hpp"
template<typename T>
class IRoomObserver
{
    private:
    public:
    IRoomObserver()=default;
    virtual RetStatus OnDataChange(T data)=0;
    virtual RetStatus OnStateConnected()=0;
    virtual RetStatus OnStateDisconnected()=0;
    ~IRoomObserver()=default;
};

