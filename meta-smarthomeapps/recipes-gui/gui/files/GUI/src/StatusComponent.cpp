
/**
    * this is the source for StatusComponent
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "StatusComponent.hpp"
#include <QLayout>
/**
    * @breif: default constructor for StatusComponent
*/
StatusComponent::StatusComponent()
{
    frame = new QFrame();
    label = new QLabel("Status: --", frame);
    auto layout= new QVBoxLayout(frame);
    layout->addWidget(label);
}

/**
 * @brief: this to get the frame
 * @param:void
 * @ret: frame of the components
 */
QFrame* StatusComponent::GetFrame() 
{
    return this->frame;
}


/**
 * @brief: on data changed function, it will be called when the status value is changed, it will update the label with the new value
 * @param:the new data
 * @ret: void
 */
void StatusComponent::OnDataChanged(const uint8_t & data) 
{
    if(RoomStatus::CONNECTED==static_cast<RoomStatus>(data))
    {
        this->label->setText("Status: Connected");
    }
    else if(RoomStatus::DISCONNECTED==static_cast<RoomStatus>(data))
    {
        this->label->setText("Status: Disconnected");
    }
}

/**
 * @brief: on connection changed function, it will be called when the status component's connection status is changed, it will update the label with the new status
 * @param:the new connection status  
 * @ret: void
*/

void StatusComponent::OnConnectionChanged(RoomStatus status) 
{
}