
/***
    * this is IRoom
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include <qframe.h>
class IRoom
{
    private:
    public:
    IRoom()=default;
    virtual QFrame * GetFrame()=0;
    ~IRoom()=default;
};

