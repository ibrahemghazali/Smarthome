/**
    * this is the source for SmartHomeRouter
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "SmartHomeRouter.hpp"
#include "ICmdRetHandler.hpp"
#include <cstdint>
#include <exception>

namespace
{
    /**
        * @breif: handler for int16 little endian values in tenths (temperature, humidity)
        * @param: key: the json key to fill
        * @param: observer: the observer of the room
        * @param: payload: the raw bytes of the message
        * @return: RetStatus::SUCCESS if decoded and forwarded, RetStatus::FAILURE otherwise
    */
    RetStatus HandleTenths(const std::string & key,
                           std::shared_ptr<IRoomObserver<nlohmann::json>> observer,
                           const std::string & payload)
    {
        if(payload.size() != 2)
        {
            return RetStatus::FAILURE;
        }
        uint16_t lo = static_cast<uint8_t>(payload[0]);
        uint16_t hi = static_cast<uint8_t>(payload[1]);
        int16_t raw = static_cast<int16_t>(static_cast<uint16_t>(lo | (hi << 8)));

        nlohmann::json data = nlohmann::json::object();
        data[key] = raw / 10.0;
        return observer->OnDataChange(data);
    }

    /**
        * @breif: handler for the one byte status (1 = online, 0 = offline)
        * @param: observer: the observer of the room
        * @param: payload: the raw bytes of the message
        * @return: RetStatus::SUCCESS if forwarded, RetStatus::FAILURE otherwise
    */
    RetStatus HandleStatus(std::shared_ptr<IRoomObserver<nlohmann::json>> observer,
                           const std::string & payload)
    {
        if(payload.size() != 1)
        {
            return RetStatus::FAILURE;
        }
        if(static_cast<uint8_t>(payload[0]) == 1)
        {
            return observer->OnStateConnected();
        }
        return observer->OnStateDisconnected();
    }
}

/**
    * @breif: constructor for SmartHomeRouter, registers the default handlers
    * @param: manager: finds the observer of a room by its name
    * @param: cmd_ret_handler: the handler for command return values
*/
SmartHomeRouter::SmartHomeRouter(std::shared_ptr<RoomObserverManager> manager,std::shared_ptr<ICmdRetHandler<std::string>>cmd_ret_handler)
    : room_observer_manager(std::move(manager)),cmd_ret_handler(cmd_ret_handler)
{
    this->handlers["temperature"] = [](std::shared_ptr<IRoomObserver<nlohmann::json>> o, const std::string & p) -> RetStatus {
        return HandleTenths("temperature", o, p);
    };
    this->handlers["humidity"] = [](std::shared_ptr<IRoomObserver<nlohmann::json>> o, const std::string & p) -> RetStatus {
        return HandleTenths("humidity", o, p);
    };
    this->handlers["status"] = [](std::shared_ptr<IRoomObserver<nlohmann::json>> o, const std::string & p) -> RetStatus {
        return HandleStatus(o, p);
    };

}

/**
    * @breif: add or replace the handler of a key
    * @param: key: last topic segment (e.g. "temperature")
    * @param: handler: function that decodes the payload and calls the observer
    * @return: RetStatus::SUCCESS if added, RetStatus::FAILURE if the key or handler is empty
*/
RetStatus SmartHomeRouter::AddHandler(const std::string & key, Handler_t handler)
{
    if(key.empty() || !handler)
    {
        return RetStatus::FAILURE;
    }
    this->handlers[key] = handler;
    return RetStatus::SUCCESS;
}

/**
    * @breif: get the room name from a topic like /<room>/...
    * @param: topic: the topic of the message
    * @param: room: receives the room name
    * @return: true if a non empty room name was found, false otherwise
*/
bool SmartHomeRouter::GetRoomName(const std::string & topic, std::string & room) const
{
    if(topic.size() < 3 || topic[0] != '/')
    {
        return false;
    }

    std::string::size_type p = topic.find('/', 1);
    if(p == std::string::npos || p == 1)
    {
        return false;
    }

    room = topic.substr(1, p - 1);
    return true;
}

/**
    * @breif: split a topic into room and key, accepts /<room>/status and /<room>/state/<key>
    * @param: topic: the topic of the message
    * @param: room: receives the room name
    * @param: key: receives the key name
    * @return: true if the topic has a valid format
*/
bool SmartHomeRouter::ParseTopic(
    const std::string& topic,
    std::string& room,
    std::string& key) const
{
    if (!GetRoomName(topic, room))
    {
        return false;
    }

    // Remove "/<room>/" from the topic
    std::string rest = topic.substr(room.size() + 2);

    if (rest.empty() || rest.find('/') != std::string::npos)
    {
        return false;
    }

    key = rest;
    return true;
}

/**
    * @breif: route a mqtt message to the observer of its room
    * @param: topic: the topic of the message
    * @param: message: the raw bytes of the payload (binary, may contain 0x00)
    * @return: RetStatus::SUCCESS if routed, RetStatus::FAILURE otherwise
*/
/**
    * @breif: route a mqtt message, command replies go to the cmd_ret handler,
    *         room state goes to the observer of the room
    * @param: topic: the topic of the message
    * @param: message: the raw bytes of the payload (binary, may contain 0x00)
    * @return: RetStatus::SUCCESS if routed, RetStatus::FAILURE otherwise
*/
RetStatus SmartHomeRouter::route(const std::string & topic, const std::string & message)
{
    std::string room;
    if(!this->GetRoomName(topic, room))
    {
        return RetStatus::FAILURE;
    }

    // command reply: /<room>/cmd_ret -> executor return queue
    if(topic == "/" + room + "/cmd_ret")
    {
        if(nullptr == this->cmd_ret_handler)
        {
            return RetStatus::FAILURE;
        }
        return this->cmd_ret_handler->Handle(
            room, std::vector<uint8_t>(message.begin(), message.end()));
    }

    // room state: /<room>/status or /<room>/state/<key> -> observer
    if(nullptr == this->room_observer_manager)
    {
        return RetStatus::FAILURE;
    }

    std::string key;
    if(!this->ParseTopic(topic, room, key))
    {
        return RetStatus::FAILURE;
    }

    auto it = this->handlers.find(key);
    if(it == this->handlers.end())
    {
        return RetStatus::FAILURE;
    }

    auto observer = this->room_observer_manager->GetObserver(room);
    if(nullptr == observer)
    {
        return RetStatus::FAILURE;
    }

    try
    {
        return it->second(observer, message);
    }
    catch(const std::exception &)
    {
        return RetStatus::FAILURE;
    }
}