
/***
    * this is IRoomCmdSender
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "common.hpp"

template<typename T>
class IRoomCmdSender
{
    private:
    public:
    IRoomCmdSender()=default;
    virtual RetStatus SendCmd(const T cmd)=0;
    ~IRoomCmdSender()=default;
};

