
/***
    * this is CommandListener
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IListener.hpp"
#include <memory>
#include "IQueue.hpp"
#include "common.hpp"
#include "Iinvoker.hpp"
class CommandListener : public IListener<json>
{
    private:
    std::shared_ptr<IQueue<json>> QueuePtr;
    std::shared_ptr<Iinvoker> invokerPtr;
    public:
    CommandListener(std::shared_ptr<IQueue<json>> queuePtr, std::shared_ptr<Iinvoker> invokerPtr):QueuePtr(queuePtr), invokerPtr(invokerPtr) {}
    virtual void listen(void) override;
    virtual RetStatus OnData(json data) override;
    ~CommandListener()=default;
};

