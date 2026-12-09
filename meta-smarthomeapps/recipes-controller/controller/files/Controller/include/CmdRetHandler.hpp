
/***
    * this is CmdRetHandler
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "ICmdRetHandler.hpp"
#include "ICommandIdGetter.hpp"
class CmdRetHandler  :public ICmdRetHandler<std::string>
{
    private:
    std::shared_ptr<ICommandIdGetter<COMMAND_ID>> commandIdGetter;
    std::map<Executor_ID,std::shared_ptr<IQueue<std::string>>> executorQueues;
    public:
    // CmdRetHandler()=default;
    CmdRetHandler(std::shared_ptr<ICommandIdGetter<COMMAND_ID>> commandIdGetter):commandIdGetter(commandIdGetter)
    {

    }
    virtual RetStatus AddRetQueue(Executor_ID id, std::shared_ptr<IQueue<std::string>> queue) override;
    virtual RetStatus Handle(const std::string & room,std::vector<uint8_t> message) override;
    ~CmdRetHandler()=default;
};

