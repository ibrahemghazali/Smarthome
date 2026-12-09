
/**
    * this is the source for ProtectedQueue
    * @breif:
    * @author: Ibraheem Tarek
*/

#include <mutex>
#include <queue>
#include <IQueue.hpp>
#include "thread"
/**
    * @breif: default constructor for ProtectedQueue
*/

template <typename T>
QueueRet ProtectedQueue<T>::Enqueue(const T& command) 
{
    std::unique_lock<std::mutex> lock(this->mtx);
    q.push(command);
    lock.unlock();
    return QueueRet::SUCCESS;
}

template <typename T>
T ProtectedQueue<T>::Dequeue()
{
    while (true)
    {
        {
            std::lock_guard<std::mutex> lock(mtx);
            if (!q.empty())
            {
                T command = std::move(q.front());
                q.pop();
                return command;
            }
        }   
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}