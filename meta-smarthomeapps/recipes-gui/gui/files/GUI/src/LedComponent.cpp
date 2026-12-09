#include <QVBoxLayout>
#include <QTimer>
#include <QSlider>
#include "LedComponent.hpp"

LedComponent::LedComponent(std::shared_ptr<LedControl> led_control,std::string room_name, uint8_t led_number)
    : led_control(led_control), room_name(room_name), led_number(led_number)
{
    led_frame = new QFrame();
    led_slider = new QSlider(Qt::Horizontal);
    led_slider->setRange(0, 255);
    led_slider->setValue(0);
    led_slider->setMinimumWidth(200);
    led_slider->setMinimumHeight(40);

    auto *layout = new QVBoxLayout(led_frame);
    layout->addWidget(led_slider);

    // Send at most one command every 100 ms, always with the latest value
    auto *timer = new QTimer(led_frame);
    timer->setSingleShot(true);
    timer->setInterval(100);

    QObject::connect(led_slider, &QSlider::valueChanged, led_frame, [timer](int) {
        timer->start();               // restarts the 100 ms countdown
    });
    QObject::connect(timer, &QTimer::timeout, led_frame, [this] {
        this->led_control->SetBrightness(this->room_name, this->led_number,
                                         static_cast<uint8_t>(led_slider->value()));
    });
}

/**
 *   @breif: this to get the frame of the led component
 * @param: none
 *  @return: QFrame*
 */

QFrame *LedComponent::GetFrame()
{
    return led_frame;
}


void LedComponent::OnDataChanged(const uint8_t  & data) 
{
    //nothing to do here, the led component does not need to react to data changes
}
void LedComponent::OnConnectionChanged(RoomStatus status) 
{
    this->status = status;
    if (status == RoomStatus::CONNECTED)
    {
        led_slider->setEnabled(true);  
        this->led_control->SetBrightness(this->room_name, this->led_number,
                                         static_cast<uint8_t>(led_slider->value()));
    }
    else if (status == RoomStatus::DISCONNECTED)
    {
        led_slider->setEnabled(false);
    }
}