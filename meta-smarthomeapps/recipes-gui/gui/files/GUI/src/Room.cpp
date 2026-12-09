
/**
    * this is the source for Room
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "Room.hpp"
#include "IRoomComponent.hpp"
#include <qgridlayout.h>

/**
    * @breif: default constructor for Room
*/
 Room::Room(std::string name,std::vector<std::shared_ptr<IRoomComponent>> components):components(components)
{
    frame = new QFrame();
    namae_label = new QLabel(QString::fromStdString(name));
    auto layout=new QGridLayout();
    layout->addWidget(namae_label,0,0,1,3);
    frame->setFrameShape(QFrame::Box);
    for(auto  i:components)
    {
        layout->addWidget(i->GetFrame());
    }
    frame->setLayout(layout);
}

/**
    * @breif: get the frame for Room
*/
 QFrame * Room::GetFrame()
 {
    return  this->frame;
 }