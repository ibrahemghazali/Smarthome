/***
    * this is common header file for the project
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include <string>
#include <vector>
#include "nlohmann/json.hpp"
#include <unordered_map>
using json_map =
    std::unordered_map<std::string, nlohmann::json>;
using json = json_map;

enum class RetStatus
{
    SUCCESS,
    FAILURE
};

enum class COMMAND_ID
{
    TURN_OFF_LIGHT,
    TURN_ON_LIGHT,
    SET_LIGHT_BRIGHTNESS,
    INVALID_COMMAND
};
struct Command
{
    std::string queue_name;
    COMMAND_ID command_id;
    std::string room;
    void * payloads;

};

enum class Executor_ID {
    GUI,
    VOICE_ASSISSTANT,
    INVALID
};

enum class RoomStatus :uint8_t 
{
    DISCONNECTED,
    CONNECTED
};

struct CommandContext {
    std::string roomName;
    COMMAND_ID commandId;
    Executor_ID executorId;
    nlohmann::json payload;
};