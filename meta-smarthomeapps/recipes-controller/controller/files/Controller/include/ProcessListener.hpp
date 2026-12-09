
/***
    * this is ProcessListener
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "PosixQueue.hpp"
#include <IListener.hpp>
#include <memory>
#include "IParser.hpp"
#include "ProcessParser.hpp"
template <typename T>
class ProcessListener :public IListener<T>
{
    private:
    std::shared_ptr<PosixQueue<T>> PosixQueuePtr;
    std::shared_ptr<ProcessParser<T>> parser;
    public:
    ProcessListener(std::shared_ptr<PosixQueue<T>> posixQueuePtr, std::shared_ptr<ProcessParser<T>> parserPtr)
        : PosixQueuePtr(posixQueuePtr), parser(parserPtr) {
            parser->SetQueueName(PosixQueuePtr->GetQueueName());
        };
    virtual void listen() override;
    virtual RetStatus OnData(T data) override;
    ~ProcessListener()=default;
};

#include "ProcessListener.tpp"