#include "CmdRetHandler.hpp"
#include "nlohmann/json.hpp"
#include "common.hpp"

#define CMD_RET_FRAME_SIZE 3
#define ESP_RET_SUCCESS    0

RetStatus CmdRetHandler::AddRetQueue(Executor_ID id, std::shared_ptr<IQueue<std::string>> queue)
{
    if(nullptr == queue)
    {
        return RetStatus::FAILURE;
    }
    this->executorQueues[id] = queue;
    return RetStatus::SUCCESS;
}

RetStatus CmdRetHandler::Handle(const std::string & room, std::vector<uint8_t> message)
{
    if(message.size() != CMD_RET_FRAME_SIZE || nullptr == this->commandIdGetter)
    {
        return RetStatus::FAILURE;
    }

    std::string command_name = this->commandIdGetter->GetCommand(static_cast<COMMAND_ID>(message[1]));
    if(command_name.empty())
    {
        return RetStatus::FAILURE;
    }

    auto it = this->executorQueues.find(static_cast<Executor_ID>(message[0]));
    if(it == this->executorQueues.end() || nullptr == it->second)
    {
        return RetStatus::FAILURE;
    }

    nlohmann::json j;
    j["RoomName"]=room;
    j[command_name] = (message[2] == ESP_RET_SUCCESS) ? "SUCCESS" : "FAILURE";

    std::string str = j.dump();
    if(it->second->Enqueue(str) != QueueRet::FAILURE)
    {
        return RetStatus::FAILURE;
    }
    return RetStatus::SUCCESS;
}