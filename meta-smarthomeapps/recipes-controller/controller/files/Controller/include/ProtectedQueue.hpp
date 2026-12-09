
/***
    * this is ProtectedQueue
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include <IQueue.hpp>
#include <mutex>
#include <queue>
#include <IQueue.hpp>
template <typename T>
class ProtectedQueue : public IQueue<T>
{
    private:
    std::mutex mtx;
    std::queue<T> q;
    public:
    ProtectedQueue()=default;
    virtual QueueRet Enqueue(const T& command) override ;
    virtual T Dequeue() override;  
    ~ProtectedQueue()=default;
};

#include <ProtectedQueue.tpp>