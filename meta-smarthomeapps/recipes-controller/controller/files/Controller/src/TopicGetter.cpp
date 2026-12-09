
/**
    * this is the source for TopicGetter
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "TopicGetter.hpp"

/**
    * @breif: this used to retunr the topic for the given room and command
*/
std::string TopicGetter::GetTopic(const std::string &RoomName,
                        const std::string &CommandName) 
{

    if(this->TopicMap.find(CommandName)==this->TopicMap.end())
    {
        return "";
    }
    else
    {
        return "/"+RoomName+"/"+this->TopicMap[CommandName];
    }
}