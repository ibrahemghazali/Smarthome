#include "TemperatureComponent.hpp"
#include <QVBoxLayout>
#include <iostream>
#include <qglobal.h>
TemperatureComponent::TemperatureComponent()
{
    frame = new QFrame();

    label = new QLabel("Temperature: -- C", frame);

    auto* layout = new QVBoxLayout(frame);
    layout->addWidget(label);

}

QFrame* TemperatureComponent::GetFrame()
{
    return frame;
}

void TemperatureComponent::OnDataChanged(const float& data)
{
    std::unique_lock<std::mutex> lock(mtx);
    if(this->status == RoomStatus::DISCONNECTED)
    {
        this->label->setText(QString("Temperature: ")+QString("---")+QString(" C"));
    }
    else
    {
        this->label->setText(QString("Temperature: ")+QString::number(data)+QString(" C"));
    }
    lock.unlock();
   
}


/**
    * @breif: on connection changed function, it will be called when the humidity component's connection status is changed, it will update the label with the new status
    * @param:the new connection status  
    * @ret: void
*/
void TemperatureComponent::OnConnectionChanged(RoomStatus status) 
{
    std::unique_lock<std::mutex> lock(this->mtx);
    this->status = status;
    lock.unlock();
}