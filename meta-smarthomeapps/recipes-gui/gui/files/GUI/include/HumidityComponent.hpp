
/***
    * this is HumidityComponent
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IObserver.hpp"
#include "IRoomComponent.hpp"
#include <QLabel>
class HumidityComponent :public IRoomComponent ,public IObserver<float>
{
    private:
    QFrame * frame;
    QLabel * label;
    std::mutex mtx;
    RoomStatus status;
    public:
    HumidityComponent();
    virtual QFrame *GetFrame() override;
    virtual void OnDataChanged(const float & data) override;
    virtual void OnConnectionChanged(RoomStatus status) override;
    ~HumidityComponent()=default;
};

