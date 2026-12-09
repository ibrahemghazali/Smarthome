
/***
    * this is IRoomDataSaver
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once

#include "common.hpp"
template <typename T>
class IRoomDataSaver
{
    private:
    public:
    IRoomDataSaver()=default;
    virtual RetStatus UpdateData(T data)=0;
    virtual T GetData()=0;
    ~IRoomDataSaver()=default;
};

