
/***
    * this is invoker
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "IExecutor.hpp"
#include "ICommandGetter.hpp"
template<typename T>
class invoker :public Iinvoker
{
    private:
    std::shared_ptr<ICommandGetter<T>> command_getter;
    std::shared_ptr<IExecutor<Executor_ID>> executor;
    public:
    invoker()=default;
    invoker(std::shared_ptr<ICommandGetter<T>> command_getter,std::shared_ptr<IExecutor<Executor_ID>> executor):
    command_getter(command_getter),executor(executor){}
    virtual RetStatus invoke(json context)override;
    ~invoker()=default;
};

#include "invoker.tpp"
