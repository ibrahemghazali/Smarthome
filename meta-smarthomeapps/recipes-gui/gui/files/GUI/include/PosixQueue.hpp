
/***
    * this is PosixQueue
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include <string>
#include <fcntl.h>           
#include <sys/stat.h>        
#include <mqueue.h>
#include <IQueue.hpp>
template <typename T>
class PosixQueue : public IQueue<T>
{
    private:
    std::string m_queueName;
    mqd_t m_queueDescriptor;
    int modes;
    int permessions;
    public:
    PosixQueue(std::string queueName); 
    PosixQueue(std::string queueName, int modes);
    PosixQueue(std::string queueName, int modes,int size);
    PosixQueue(std::string queueName, int modes,int size,int msg_sizPe);
    PosixQueue(const PosixQueue & obj);
    PosixQueue(PosixQueue && obj);
    PosixQueue& operator =(PosixQueue && obj);
    PosixQueue& operator =(const PosixQueue & obj);
    virtual QueueRet Enqueue(const T& command) override;
    std::string GetQueueName();
    virtual T Dequeue() override;
    ~PosixQueue();
};


#include "PosixQueue.tpp"