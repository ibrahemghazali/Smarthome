
/***
    * this is IObserver
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "common.hpp"
#include <mutex>
template <typename T>
class IObserver
{
    private:

    public:
    IObserver()=default;
    virtual void OnDataChanged(const T & data)=0;
    virtual void OnConnectionChanged(RoomStatus status)=0;
    ~IObserver()=default;
};

