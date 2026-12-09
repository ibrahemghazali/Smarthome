
/***
    * this is LedComponent
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IObserver.hpp"
#include "IRoomComponent.hpp"
#include <QSlider>
#include "LedControl.hpp"
class LedComponent :public IRoomComponent, public IObserver<uint8_t>
{
    private:
    QSlider *led_slider;
    QFrame *led_frame;
    std::shared_ptr<LedControl> led_control;
    std::string room_name;
    uint8_t led_number;
    RoomStatus status;
    public:
    LedComponent(std::shared_ptr<LedControl> led_control, std::string room_name, uint8_t led_number);
    virtual void OnDataChanged(const uint8_t  & data) override;
    virtual void OnConnectionChanged(RoomStatus status) override;
    virtual QFrame *GetFrame()override;

    ~LedComponent()=default;
};

