
/***
    * this is StatusComponent
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IRoomComponent.hpp"
#include <qlabel.h>
#include "IObserver.hpp"
class StatusComponent :public IObserver<uint8_t>,public IRoomComponent
{
    private:
    QFrame * frame;
    QLabel * label;
    public:
    StatusComponent();
    virtual QFrame* GetFrame() override;
    virtual void OnDataChanged(const uint8_t  & data) override;
virtual void OnConnectionChanged(RoomStatus status) override;
    ~StatusComponent()=default;
};

