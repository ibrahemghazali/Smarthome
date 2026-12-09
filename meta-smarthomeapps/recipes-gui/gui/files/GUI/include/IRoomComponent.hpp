
/***
    * this is IRoomComponent
    * @brief: Interface for room components
    * @author: Ibraheem Tarek

*/
#pragma once
#include "common.hpp"
#include <qframe.h>
class IRoomComponent
{
    private:
    public:
    IRoomComponent()=default;
    virtual QFrame *GetFrame()=0;
    ~IRoomComponent()=default;

};

