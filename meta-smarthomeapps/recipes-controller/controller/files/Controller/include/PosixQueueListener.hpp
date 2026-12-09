
/***
    * this is PosixQueueListener
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IListener.hpp"
#include <memory>
#include <PosixQueue.hpp>
#include <thread>
template <typename T>
class PosixQueueListener : public IListener<T>
{
    private:
    std::shared_ptr<PosixQueue<T>> queue;
    public:
    PosixQueueListener(std::shared_ptr<PosixQueue<T>> queue):queue(queue){}
    void listen() override;
    RetStatus OnData(T data) override;
    ~PosixQueueListener()=default;
};
#include <PosixQueueListener.tpp>
