/***
    * this is SmartHomeRouter
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include <functional>
#include <map>
#include <memory>
#include <string>
#include "IRoom.hpp"
#include "IRouter.hpp"
#include "RoomObserverManager.hpp"
#include "common.hpp"
#include "ICmdRetHandler.hpp"

class SmartHomeRouter : public IRouter
{
    private:
    using Handler_t = std::function<RetStatus(std::shared_ptr<IRoomObserver<nlohmann::json>> observer, const std::string & payload)>;

    std::map<std::string, Handler_t> handlers;
    std::shared_ptr<RoomObserverManager> room_observer_manager;
    std::shared_ptr<ICmdRetHandler<std::string>> cmd_ret_handler;
    bool GetRoomName(const std::string & topic, std::string & room) const;
    bool ParseTopic(const std::string & topic, std::string & room, std::string & key) const;

    public:
    SmartHomeRouter(std::shared_ptr<RoomObserverManager> manager,std::shared_ptr<ICmdRetHandler<std::string>> cmd_ret_handler);
    SmartHomeRouter(std::shared_ptr<RoomObserverManager> manager, std::shared_ptr<ICmdRetHandler<std::string>> cmd_ret_handler, std::map<std::string, Handler_t> handlers);
    RetStatus AddHandler(const std::string & key, Handler_t handler);
    virtual RetStatus route(const std::string & topic, const std::string & message) override;
    virtual ~SmartHomeRouter()=default;
};