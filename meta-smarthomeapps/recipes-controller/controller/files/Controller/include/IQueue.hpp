
/***
    * this is IQueue
    * @breif:interface for Queue objects
    * @author: Ibraheem Tarek

*/
#pragma once
enum class QueueRet
{
    FAILURE,
    SUCCESS
};
template <typename T>
class IQueue 
{
    private:
    public:
    IQueue()=default;
    virtual QueueRet Enqueue(const T& command) = 0;
    virtual T Dequeue() = 0;  
    ~IQueue()=default;
};

