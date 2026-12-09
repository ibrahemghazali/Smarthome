
/***
    * this is TemperatureComponent
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IRoomComponent.hpp"
#include "IObserver.hpp"
#include "QLabel"
#pragma once

#include <QObject>
#include <QFrame>
#include <QLabel>
#include "IObserver.hpp"

class TemperatureComponent :
    public IObserver<float>,
    public IRoomComponent
{

    private:
    QFrame* frame;
    RoomStatus status;
    std::mutex mtx;
    QLabel* label;
public:
    explicit TemperatureComponent();

    QFrame* GetFrame() override;

    void OnDataChanged(const float& data) override;
    void OnConnectionChanged(RoomStatus status) override;
    ~TemperatureComponent()=default;


};

