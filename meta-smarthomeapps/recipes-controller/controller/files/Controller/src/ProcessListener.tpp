
/**
    * this is the source for ProcessListener
    * @breif:
    * @author: Ibraheem Tarek
*/

#include <thread>
#include "PosixQueue.hpp"
#include <IListener.hpp>
#include <memory>
#include "IParser.hpp"
/**
    * @breif:create thread and listen for the queue
    * @param: void 
    * @ret: void 
*/
template<typename T>
void ProcessListener<T>::listen() 
{
    std::thread ([this]{

        while(true)
        {
            T data = PosixQueuePtr->Dequeue();
            if(data.empty())
            {
                continue;
            }
            RetStatus status = this->OnData(data);
            if(status == RetStatus::FAILURE)
            {
                std::cout << "Error in processing the data" << std::endl;
            }
        std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }).detach();
}

/**
    * @breif: process the data and send it to the parser
    * @param: data to be processed
    * @ret: RetStatus
*/
template<typename T>
RetStatus ProcessListener<T>::OnData(T data) 
{
    RetStatus status = parser->parse(data);
    if(status == RetStatus::FAILURE)
    {
        std::cout << "Error in parsing the data" << std::endl;
        return RetStatus::FAILURE;
    }
    std::cout<<"data is "<<data<<std::endl;
    return RetStatus::SUCCESS;
}