
/***
    * this is IExecutor
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include <vector>
#include <utility>
#include <string>
#include "common.hpp"
template<typename T>
class IExecutor
{
    private:

    public:
    IExecutor()=default;
    virtual T GetExecutorID(std::string QueueName)=0;
    virtual std::string GetQueueRetName(T id)=0;
    ~IExecutor()=default;
};

