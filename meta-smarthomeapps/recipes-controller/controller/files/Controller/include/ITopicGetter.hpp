
/***
    * this is ITopicGetter
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include <string>
class ITopicGetter
{
    private:
    public:
    ITopicGetter()=default;
   virtual std::string GetTopic(const std::string &RoomName,
                        const std::string &CommandName) =0;
    ~ITopicGetter()=default;
};

