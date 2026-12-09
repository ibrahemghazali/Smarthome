
/**
    * this is the source for Executor
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "Executor.hpp"

/**
    * @breif: default constructor for Executor
*/
Executor_ID Executor::GetExecutorID(std::string QueueName) 
{
    for(const auto& item : queue_id_ret_map)
    {
        if(std::get<0>(item) == QueueName)
        {
            return std::get<1>(item);
        }
    }
    return Executor_ID::INVALID; // Default value if not found
}

std::string Executor::GetQueueRetName(Executor_ID id)
{
    for(const auto& item : queue_id_ret_map)
    {
        if(std::get<1>(item) == id)
        {
            return std::get<2>(item);
        }
    }
    return "";
}