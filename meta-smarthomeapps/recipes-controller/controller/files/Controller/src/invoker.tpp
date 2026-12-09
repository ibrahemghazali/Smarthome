
/**
    * this is the source for invoker
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "Iinvoker.hpp"
#include "ICommandGetter.hpp"

/**
    * @breif: default constructor for invoker
*/
template<typename T>
RetStatus invoker<T>::invoke(json context)
{
    try
    {
        if(nullptr==this->command_getter||nullptr==this->executor)
        {
            return RetStatus::FAILURE;
        }
        else
        {
            auto cmd=this->command_getter->GetCommand(context["CommandName"]);
            std::cout<<"Command Name: "<<context["CommandName"]<<std::endl;
            
            if(nullptr==cmd)
            {
                return RetStatus::FAILURE;
            }
            else
            {
                auto id=this->executor->GetExecutorID(context["QueueName"]);
                std::cout<<"queue name "<<context["QueueName"]<<std::endl;
                if(id==Executor_ID::INVALID)
                {
                    return RetStatus::FAILURE;
                }
                CommandContext cmd_context;
                cmd_context.executorId=id;
                cmd_context.payload=context["payload"];
                cmd_context.roomName=context["payload"]["room_name"];
                RetStatus status=cmd->execute(cmd_context);
                if(RetStatus::FAILURE==status)
                {
                    return RetStatus::FAILURE;
                }
            }
        }
    }
    catch (std::exception &)
    {
        return RetStatus::FAILURE;
    }
    return RetStatus::SUCCESS;
}