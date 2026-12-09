
/***
    * this is Executor
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IExecutor.hpp"
class Executor : public IExecutor<Executor_ID>
{
    private:
    //std::string queue_name;
    //executor_id
    //std::string queue_ret_name
    std::vector<std::tuple<std::string,Executor_ID,std::string>> queue_id_ret_map
    {
        {"/GUI",Executor_ID::GUI,"/GUI_RET"}
    };
    public:
    Executor()=default;
    Executor(std::vector<std::tuple<std::string,Executor_ID,std::string>> queue_id_ret_map):queue_id_ret_map(queue_id_ret_map){}
    virtual  Executor_ID GetExecutorID(std::string QueueName) override;
    virtual std::string GetQueueRetName(Executor_ID id)override;
    ~Executor()=default;
};

