
/**
    * this is the source for HumidityComponent
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "HumidityComponent.hpp"
#include <QLayout>
/**
    * @breif: constructor for the HumidityComponent, it will create a frame and a label to display the humidity value
    * @param:void 
    * @ret: void 
*/
HumidityComponent::HumidityComponent()
{
    frame = new QFrame();
    label = new QLabel();
    label->setText("Humidity:\n-- %");
    frame->setFrameShape(QFrame::Box);
    frame->setFrameShadow(QFrame::Raised);
    auto layout = new QVBoxLayout(frame);
    layout->addWidget(label);
}


/**
    * @breif: this to get the frame 
    * @param:void 
    * @ret: frame of the components
*/
QFrame* HumidityComponent::GetFrame()
{
    return this->frame;
}


/**
    * @breif: on data changed function, it will be called when the humidity value is changed, it will update the label with the new value
    * @param:the new data  
    * @ret: void
*/
void HumidityComponent::OnDataChanged(const float & data) 
{
    std::lock_guard<std::mutex> lock(this->mtx);
    if(this->status == RoomStatus::DISCONNECTED)
    {
        this->label->setText("Humidity:--- %");
    }
    else
    {
        this->label->setText("Humidity:"+QString::number(data)+" %");
    }
}

/**
    * @breif: on connection changed function, it will be called when the humidity component's connection status is changed, it will update the label with the new status
    * @param:the new connection status  
    * @ret: void
*/
void HumidityComponent::OnConnectionChanged(RoomStatus status) 
{
    std::unique_lock<std::mutex> lock(this->mtx);
    this->status = status;
    lock.unlock();
}