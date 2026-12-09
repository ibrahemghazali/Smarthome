
/**
    * this is the source for CommandListener
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "CommandListener.hpp"
#include <thread>

/**
    * @breif: default constructor for CommandListener
*/
void CommandListener::listen(void) 
{
    std::thread ([this]
    {
        while(true)
        {
            auto data = QueuePtr->Dequeue();
            if(!data.empty())
            {
                OnData(data);
                data.clear();
            }
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }).detach();
}
RetStatus CommandListener::OnData(json data)
{
    
    invokerPtr->invoke(data);
    return RetStatus::SUCCESS;
}

