#include <iostream>
#include <memory>
#include <map>
#include <vector>
#include <string>
#include <thread>
#include <chrono>
#include <fcntl.h>

#include <QApplication>
#include <QFrame>
#include <QGridLayout>
#include <QFont>

#include "DataNotifier.hpp"
#include "IMemoryFeatcher.hpp"
#include "IObserver.hpp"
#include "TemperatureComponent.hpp"
#include "HumidityComponent.hpp"
#include "MemoryFeatcher.hpp"
#include "PosixStorage.hpp"
#include "PosixSem.hpp"
#include "StatusComponent.hpp"
#include "Room.hpp"
#include "ICommandSender.hpp"
#include "LedControl.hpp"
#include "CommandSender.hpp"
#include "LedComponent.hpp"
#include "PosixQueue.hpp"

struct RoomUI
{
    std::shared_ptr<TemperatureComponent> temperature;
    std::shared_ptr<HumidityComponent>    humidity;
    std::shared_ptr<StatusComponent>      status;
    std::shared_ptr<ICommandSender>       command_sender;
    std::shared_ptr<LedControl>           led_control;
    std::shared_ptr<LedComponent>         led_component;
    std::shared_ptr<Room>                 room;
    std::shared_ptr<MemoryFeatcher>       fetcher;
    std::unique_ptr<DataNotifier<float>>   notifier;         // temperature, humidity
    std::unique_ptr<DataNotifier<uint8_t>> status_notifier;  // status
    std::unique_ptr<DataNotifier<uint8_t>> led_status_notifier;  // led status
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setStyle("Fusion");
    app.setFont(QFont("DejaVu Sans", 14));
    app.setStyleSheet(R"(
        QWidget#mainFrame   { background:#1e1e2e; }
        QFrame#card         { background:#2a2a3c; border-radius:12px; }
        QLabel              { color:#e6e6e6; font-size:20px; background:transparent; }
        QLabel:disabled     { color:#6c6c7c; }
        QProgressBar        { border:none; border-radius:8px; background:#3a3a4c;
                              color:#ffffff; text-align:center; min-height:24px; }
        QProgressBar::chunk { background:#00bfa5; border-radius:8px; }
        QPushButton         { background:#00bfa5; color:#101010; border-radius:8px;
                              padding:10px 20px; font-size:20px; }
        QPushButton:pressed { background:#009688; }
        QSlider::groove:horizontal { height:8px; background:#3a3a4c; border-radius:4px; }
        QSlider::handle:horizontal { background:#00bfa5; width:28px; margin:-10px 0; border-radius:14px; }
        QSlider::sub-page:horizontal { background:#00bfa5; border-radius:4px; }
    )");

    // Queues
    auto queue     = std::make_shared<PosixQueue<std::string>>("/GUI",     O_RDWR | O_CREAT, 10, 1024);
    auto queue_ret = std::make_shared<PosixQueue<std::string>>("/GUI_RET", O_RDWR | O_CREAT, 10, 1024);

    auto buildRoom = [&](const std::string &name) {
        auto r = std::make_unique<RoomUI>();

        r->temperature    = std::make_shared<TemperatureComponent>();
        r->humidity       = std::make_shared<HumidityComponent>();
        r->status         = std::make_shared<StatusComponent>();
        r->command_sender = std::make_shared<CommandSender>(queue, name);
        r->led_control    = std::make_shared<LedControl>(r->command_sender);
        r->led_component  = std::make_shared<LedComponent>(r->led_control, name, 0);

        std::vector<std::shared_ptr<IRoomComponent>> components = {
            r->temperature, r->humidity, r->status, r->led_component};
        r->room = std::make_shared<Room>(name, components);
        r->room->GetFrame()->setObjectName("card");
        r->room->GetFrame()->setMinimumSize(300, 300);

        r->fetcher = std::make_shared<MemoryFeatcher>(
            std::unique_ptr<IStorage<std::string>>(
                new PosixStorage("/" + name + "_storage", O_RDWR, 0666, 4096)),
            std::unique_ptr<PosixSem>(
                new PosixSem("/" + name + "_sem", O_RDWR)));

        // Sensor values: one observer per key
        r->notifier = std::make_unique<DataNotifier<float>>(
            r->fetcher,
            std::map<std::string, std::shared_ptr<IObserver<float>>>{
                {"temperature", r->temperature},
                {"humidity",    r->humidity},
            });

        // Status value
        r->status_notifier = std::make_unique<DataNotifier<uint8_t>>(
            r->fetcher,
            std::map<std::string, std::shared_ptr<IObserver<uint8_t>>>{
                {"status", r->status},
            });
        
        // Led status value
        r->led_status_notifier = std::make_unique<DataNotifier<uint8_t>>(
            r->fetcher,
            std::map<std::string, std::shared_ptr<IObserver<uint8_t>>>{
                {"status", r->led_component}
            });
        return r;
    };

    std::vector<std::unique_ptr<RoomUI>> rooms;
    rooms.push_back(buildRoom("room0"));
    rooms.push_back(buildRoom("room1"));
    rooms.push_back(buildRoom("kitchen"));
    rooms.push_back(buildRoom("livingroom"));

    QFrame *mainFrame = new QFrame();
    mainFrame->setObjectName("mainFrame");
    QGridLayout *mainLayout = new QGridLayout(mainFrame);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);
    for (size_t i = 0; i < rooms.size(); ++i)
        mainLayout->addWidget(rooms[i]->room->GetFrame(), i / 2, i % 2);
    mainFrame->setWindowTitle("Smart Home GUI");
    mainFrame->showFullScreen();

    for (auto &r : rooms)
    {
        r->notifier->listen();
        r->status_notifier->listen();
        r->led_status_notifier->listen();
    }

    //replies
    std::thread([queue_ret] {
        while (true)
        {
            std::string ret = queue_ret->Dequeue();
            if (!ret.empty())
                std::cout << "gui reply: " << ret << std::endl;
            else
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    }).detach();

    return app.exec();
}