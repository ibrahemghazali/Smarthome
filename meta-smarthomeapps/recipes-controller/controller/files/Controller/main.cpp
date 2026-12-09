#include <iostream>
#include <thread>
#include <chrono>
#include <fcntl.h>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include "IQueue.hpp"
#include "PosixQueue.hpp"
#include "ProtectedQueue.hpp"
#include "IListener.hpp"
#include "JsonParser.hpp"
#include "ProcessListener.hpp"
#include "SmartHomeMqttClient.hpp"
#include "ICommandGetter.hpp"
#include "CommandListener.hpp"
#include "CommandGetter.hpp"
#include "Iinvoker.hpp"
#include "invoker.hpp"
#include "CommandIdGetter.hpp"
#include "TurnOnCommand.hpp"
#include "Room.hpp"
#include "RoomDataSaver.hpp"
#include "RoomObserver.hpp"
#include "RoomObserverManager.hpp"
#include "SmartHomeRouter.hpp"
#include "ICmdRetHandler.hpp"
#include "CmdRetHandler.hpp"
#include "IRoomCmdSender.hpp"
#include "RoomCmdSender.hpp"
#include "PosixSem.hpp"
#include "PosixStorage.hpp"
#include "Executor.hpp"
#include "TurnOffCommand.hpp"
#include "RoomManager.hpp"
#include "SetBrightnessCommand.hpp"

// Everything that belongs to one room and must stay alive
struct RoomEntry
{
    std::shared_ptr<IRoom> room;
    std::shared_ptr<IRoomDataSaver<nlohmann::json>> data_saver;
    std::shared_ptr<IRoomObserver<nlohmann::json>> observer;
    std::shared_ptr<IRoomCmdSender<Cmd_t>> cmd_sender;
};

int main()
{
    std::shared_ptr<PosixQueue<std::string>> proccess_queue =
        std::make_shared<PosixQueue<std::string>>("/GUI", O_RDWR|O_CREAT, 10, 1024);
    std::shared_ptr<IQueue<json>> command_queue = std::make_shared<ProtectedQueue<json>>();
    std::shared_ptr<ProcessParser<std::string>> parser = std::make_shared<JsonParser>(command_queue);

    std::shared_ptr<PosixQueue<std::string>> gui_ret_queue =
        std::make_shared<PosixQueue<std::string>>("/GUI_RET", O_RDWR|O_CREAT|O_NONBLOCK, 10, 1024);


    std::shared_ptr<RoomObserverManager> observer_manager = std::make_shared<RoomObserverManager>();

    std::vector<RoomEntry> rooms;
    auto buildRoom = [&](const std::string &name) {
        RoomEntry e;
        e.room = std::make_shared<Room>(name);
        e.data_saver = std::make_shared<RoomDataSaver>(
            e.room,
            std::unique_ptr<PosixSem>(new PosixSem("/" + name + "_sem", O_RDWR|O_CREAT, 0666, 1)),
            std::unique_ptr<IStorage<std::string>>(
                new PosixStorage("/" + name + "_storage", O_RDWR|O_CREAT, 0666, 4096)));
        e.observer = std::make_shared<RoomObserver>(e.data_saver, e.room);
        observer_manager->AddObserver(e.observer, e.room);
        rooms.push_back(e);
    };

    buildRoom("room0");
    buildRoom("room1");
    buildRoom("kitchen");
    buildRoom("livingroom");


    std::shared_ptr<ICommandIdGetter<COMMAND_ID>> command_id_getter = std::make_shared<CommandIdGetter>();
    std::shared_ptr<ICmdRetHandler<std::string>> cmd_ret_handler = std::make_shared<CmdRetHandler>(command_id_getter);
    cmd_ret_handler->AddRetQueue(Executor_ID::GUI, gui_ret_queue);


    std::shared_ptr<IRouter> router = std::make_shared<SmartHomeRouter>(observer_manager, cmd_ret_handler);

    //mqtt client
    CertificationsPath certs;
    certs.ca_path = "/etc/certs/ca.crt";

    std::shared_ptr<IMqttClient> client =
        std::make_shared<SmartHomeMqttClient>("ssl://192.168.1.6:8883", "controller", certs, router);

    std::cout << "Starting SmartHome Controller..." << std::endl;
    client->connect();
    std::this_thread::sleep_for(std::chrono::seconds(2));

    client->subscribe("/room0/#");


    std::shared_ptr<RoomManager<Cmd_t>> room_manager = std::make_shared<RoomManager<Cmd_t>>();
    for (auto &e : rooms)
    {
        e.cmd_sender = std::make_shared<RoomCmdSender>(client, e.room);
        room_manager->AddRoomCmdSender(e.room->GetRoomName(), e.cmd_sender);
    }

    std::map<std::string, Icommand_t<COMMAND_ID>> commandMap =
    {
        {"LEDON", std::make_shared<TurnOnCommand>(room_manager)},
        {"LEDOFF", std::make_shared<TurnOffCommand>(room_manager)},
        {"SET_BRIGHTNESS", std::make_shared<SetBrightnessCommand>(room_manager)}
    };
    std::shared_ptr<ICommandGetter<COMMAND_ID>> command_getter =
        std::make_shared<CommandGetter<COMMAND_ID>>(commandMap);
    std::shared_ptr<Iinvoker> invoker1 =
        std::make_shared<invoker<COMMAND_ID>>(command_getter, std::make_shared<Executor>());

    //listener
    std::shared_ptr<IListener<std::string>> listener =
        std::make_shared<ProcessListener<std::string>>(proccess_queue, parser);
    std::shared_ptr<IListener<json>> listener2 =
        std::make_shared<CommandListener>(command_queue, invoker1);
    listener->listen();
    listener2->listen();

    //loop
    while (true)
    {
        std::this_thread::sleep_for(std::chrono::seconds(3));

        std::string reply = gui_ret_queue->Dequeue();
        if (!reply.empty())
            std::cout << "gui reply: " << reply << std::endl;
    }
}