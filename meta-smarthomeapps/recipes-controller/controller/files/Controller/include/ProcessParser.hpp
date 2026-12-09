
/***
    * this is ProcessParser
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IParser.hpp"
template<typename T>
class ProcessParser :public IParser<T>
{
    private:
    public:
    ProcessParser()=default;
    virtual RetStatus parse(T data) =0;
    virtual void SetQueueName(const std::string& queueName) = 0;
    ~ProcessParser()=default;
};

