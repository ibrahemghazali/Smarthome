
/**
    * this is the source for PosixQueueListener
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "IListener.hpp"
#include <chrono>
#include <memory>
#include <PosixQueue.hpp>
#include <thread>

/**
    * @breif: listen for data 
    * @param: void
    * @return: void
*/
template<typename T>
void PosixQueueListener<T>::listen()
{
    std::thread([this](){
        while(true)
        {
            T data = queue->Dequeue();
            OnData(data);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }).detach();
}

/**
    * @breif: notifies the listener with the data received from the queue
    * @param: data: the data received from the queue
    * @return: RetStatus: the status of the operation
*/

template<typename T>
RetStatus PosixQueueListener<T>::OnData(T data)
{
    std::cout<<"data received "<<data<<std::endl;
    return RetStatus::FAILURE;
}