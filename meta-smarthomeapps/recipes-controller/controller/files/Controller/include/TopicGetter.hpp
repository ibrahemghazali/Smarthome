
/***
    * this is TopicGetter
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "ITopicGetter.hpp"
#include <map>
class TopicGetter :public ITopicGetter
{
    private:
    std::map<std::string,std::string> TopicMap
    ={
        {"LEDON","/led_state"}
    };
    public:
    TopicGetter()=default;
    TopicGetter(const std::map<std::string,std::string> &TopicMap):TopicMap(TopicMap)
    {}
    virtual std::string GetTopic(const std::string &RoomName,
                        const std::string &CommandName) override;
    ~TopicGetter()=default;
};

