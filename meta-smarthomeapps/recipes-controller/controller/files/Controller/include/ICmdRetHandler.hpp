
/***
    * this is ICmdRetHandler
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include <IQueue.hpp>
#include "common.hpp"
template<typename T>
class ICmdRetHandler
{
    private:
    std::map<Executor_ID,std::shared_ptr<IQueue<T>>> executorQueues;
    public:
    ICmdRetHandler()=default;
    ICmdRetHandler(const ICmdRetHandler & obj)=delete;
    ICmdRetHandler& operator =(const ICmdRetHandler & obj)=delete;
    virtual RetStatus AddRetQueue(Executor_ID id, std::shared_ptr<IQueue<T>> queue)=0;
    virtual RetStatus Handle(const std::string & room, std::vector<uint8_t> message)=0;
    ~ICmdRetHandler()=default;
};

