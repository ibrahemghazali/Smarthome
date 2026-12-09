
/***
    * this is Room
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include <qframe.h>
#include <qlabel.h>
#include "IRoom.hpp"
#include "IRoomComponent.hpp"
class Room : public IRoom
{
    private:
    QFrame * frame;
    std::vector<std::shared_ptr<IRoomComponent>> components;
    QLabel* namae_label;
    public:
    Room(std::string name,std::vector<std::shared_ptr<IRoomComponent>> components);
    virtual QFrame * GetFrame() override;
    ~Room()=default;
};

