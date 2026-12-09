/**
    * this is the source for PosixQueue
    * @breif:
    * @author: Ibraheem Tarek
*/

#include <cstddef>
#include <mqueue.h>
#include <fcntl.h>
#include <string>
#include <iostream>
#include <utility>
#include <mutex>
#include <queue>
#include <IQueue.hpp>
/**
    * @breif: default constructor for PosixQueue\
    * @param: string name of the queue
*/
template <typename T>
PosixQueue<T>::PosixQueue(std::string queueName)
    : m_queueName(std::move(queueName)), m_queueDescriptor(-1), modes(O_RDWR|O_CREAT), permessions(644)
{
    if(m_queueName.empty())
    {
        std::cout<<"error in creating the queue"<<std::endl;
        return ;
    }
    m_queueDescriptor = mq_open(m_queueName.c_str(), this->modes);
    
    if(m_queueDescriptor == (mqd_t)-1)
    {
        std::cout<<"error in opening the queue"<<std::endl;
    }
}


/**
    * @breif: default constructor for PosixQueue
    * @param: string name of the queue
    * @param: modes for opening the queue
    * size of the queue
*/
template <typename T>
PosixQueue<T>::PosixQueue(std::string queueName, int modes,int size)
    : m_queueName(std::move(queueName)), m_queueDescriptor(-1), modes(modes), permessions(0644)
{
    if(m_queueName.empty())
    {
        std::cout<<"error in creating the queue"<<std::endl;
        return ;
    }

    if(this->modes & O_CREAT)
    {
        mq_attr attr{};
        attr.mq_maxmsg  =size;
        attr.mq_msgsize = sizeof(T);
        m_queueDescriptor = mq_open(m_queueName.c_str(), this->modes, permessions, &attr);
    }
    else
    {
        m_queueDescriptor = mq_open(m_queueName.c_str(), this->modes);
    }

    if(m_queueDescriptor == (mqd_t)-1)
    {
        perror("mq_open");   // needs <cstdio>
    }
}

/**
    * @breif: default constructor for PosixQueue
    * @param: string name of the queue
    * @param: modes for opening the queue
    * size of the queue
    * @param: size of each message in the queue
*/
template <typename T>
PosixQueue<T>::PosixQueue(std::string queueName, int modes,int size,int msg_size)
    : m_queueName(std::move(queueName)), m_queueDescriptor(-1), modes(modes), permessions(0644)
{
    if(m_queueName.empty())
    {
        std::cout<<"error in creating the queue"<<std::endl;
        return ;
    }

    if(this->modes & O_CREAT)
    {
        mq_attr attr{};
        attr.mq_maxmsg  =size;
        attr.mq_msgsize = msg_size;
        m_queueDescriptor = mq_open(m_queueName.c_str(), this->modes, permessions, &attr);
    }
    else
    {
        m_queueDescriptor = mq_open(m_queueName.c_str(), this->modes);
    }

    if(m_queueDescriptor == (mqd_t)-1)
    {
        perror("mq_open");   // needs <cstdio>
    }
}
template <typename T>
PosixQueue<T>::PosixQueue(std::string queueName, int modes)
    : m_queueName(std::move(queueName)), m_queueDescriptor(-1), modes(modes), permessions(0644)
{
    if(m_queueName.empty())
    {
        std::cout<<"error in creating the queue"<<std::endl;
        return ;
    }

    if(this->modes & O_CREAT)
    {
        mq_attr attr{};
        attr.mq_maxmsg  =10;
        attr.mq_msgsize = sizeof(T);
        m_queueDescriptor = mq_open(m_queueName.c_str(), this->modes, permessions, &attr);
    }
    else
    {
        m_queueDescriptor = mq_open(m_queueName.c_str(), this->modes);
    }

    if(m_queueDescriptor == (mqd_t)-1)
    {
        perror("mq_open");   // needs <cstdio>
    }
}
/**
    * @breif: copy constructor for PosixQueue
*/
template <typename T>
PosixQueue<T>::PosixQueue(const PosixQueue & obj)
    : m_queueName(obj.m_queueName), m_queueDescriptor(-1), modes(obj.modes), permessions(obj.permessions)
{

    m_queueDescriptor = mq_open(m_queueName.c_str(),modes & ~O_CREAT);
    if(m_queueDescriptor == (mqd_t)-1)
    {
        std::cout<<"error in opening the queue"<<std::endl;
        return ;
    }
}

/**
    * @breif: move constructor for PosixQueue
*/
template <typename T>
PosixQueue<T>::PosixQueue(PosixQueue && obj)
    : m_queueName(std::move(obj.m_queueName)), m_queueDescriptor(obj.m_queueDescriptor),
      modes(obj.modes), permessions(obj.permessions)
{
    obj.m_queueDescriptor=-1;
    obj.m_queueName.clear();
}

/**
    * @breif: copy assignment operator for PosixQueue
*/
template <typename T>
PosixQueue<T>& PosixQueue<T>::operator=(const PosixQueue & obj)
{
    if(this != &obj)
    {
        // close the old descriptor first so it does not leak
        if(m_queueDescriptor != (mqd_t)-1)
        {
            mq_close(m_queueDescriptor);
        }
        m_queueName = obj.m_queueName;
        this->modes=obj.modes;
        this->permessions=obj.permessions;
        m_queueDescriptor = mq_open(m_queueName.c_str(),modes & ~O_CREAT);
        if(m_queueDescriptor == (mqd_t)-1)
        {
            std::cout<<"error in opening the queue"<<std::endl;
        }
    }
    return * this;
}

/**
    * @breif: move assignment operator for PosixQueue
*/
template <typename T>
PosixQueue<T>& PosixQueue<T>::operator=(PosixQueue && obj)
{
    if(this != &obj)
    {
        if(m_queueDescriptor != (mqd_t)-1)
        {
            mq_close(this->m_queueDescriptor);
        }
        this->m_queueName = std::move(obj.m_queueName);
        this->modes = obj.modes;
        this->permessions = obj.permessions;
        this->m_queueDescriptor = obj.m_queueDescriptor;
        obj.m_queueDescriptor=-1;
        obj.m_queueName.clear();
    }
    return *this;
}

/**
 * @brief: enqueue function for PosixQueue
 * @param: reference to the command to be enqueued
 * @return: QueueRet indicating success or failure
 */
template<typename T>
QueueRet PosixQueue<T>::Enqueue(const T& command) 
{
    if(m_queueDescriptor != (mqd_t)-1)
    {
        if(mq_send(m_queueDescriptor, reinterpret_cast<const char*>(&command), sizeof(T), 0) == -1)
        {
            std::cout << "error in sending the command to the queue" << std::endl;
            return QueueRet::FAILURE;
        }
        return QueueRet::SUCCESS;
    }
    else
    {
        std::cout << "queue descriptor is invalid" << std::endl;
        return QueueRet::FAILURE;
    }
}
template<>
QueueRet PosixQueue<std::string>::Enqueue(const std::string& command) 
{
    if(m_queueDescriptor != (mqd_t)-1)
    {
        if(mq_send(m_queueDescriptor, command.c_str(), command.size() + 1, 0) == -1)
        {
            std::cout << "error in sending the command to the queue" << std::endl;
            return QueueRet::FAILURE;
        }
        return QueueRet::SUCCESS;
    }
    else
    {
        std::cout << "queue descriptor is invalid" << std::endl;
        return QueueRet::FAILURE;
    }
}


/**
 * @brief: dequeue function for PosixQueue
 * @param: void 
 * @ret: the dequeued element
 */
template <typename T>
T PosixQueue<T>::Dequeue()
{
    T element;
    if(m_queueDescriptor != (mqd_t)-1)
    {
        mq_receive(m_queueDescriptor, reinterpret_cast<char*>(&element), sizeof(T), nullptr);
    }
    return element;
}

template<>
std::string PosixQueue<std::string>::Dequeue()
{
    if (m_queueDescriptor == (mqd_t)-1)
        return {};

    mq_attr attr{};
    if (mq_getattr(m_queueDescriptor, &attr) == -1)
        return {};

    std::vector<char> buf(attr.mq_msgsize);
    ssize_t n = mq_receive(m_queueDescriptor, buf.data(), buf.size(), nullptr);
    if (n < 0)
        return {};                                   

    return std::string(buf.data(), static_cast<size_t>(n));
}

/**
 * @brief:get the name of the queue 
 * @param : void 
 * @ret: std::string of queue name 
 */
template <typename T>
std::string PosixQueue<T>::GetQueueName()
{
    return this->m_queueName;
}
/**
    * @brief: destructor for PosixQueue
*/
template <typename T>
PosixQueue<T>::~PosixQueue()
{
    if(m_queueDescriptor != (mqd_t)-1)
    {
        mq_close(this->m_queueDescriptor);
    }
}