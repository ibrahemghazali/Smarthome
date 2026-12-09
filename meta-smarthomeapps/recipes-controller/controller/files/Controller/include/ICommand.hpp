
/***
    * this is ICommand
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "common.hpp"
#include "IExecutor.hpp"
template <typename T>
class ICommand
{
    private:
    public:
    ICommand()=default;
    virtual RetStatus execute(const CommandContext &context)=0;
    ~ICommand()=default;
};

