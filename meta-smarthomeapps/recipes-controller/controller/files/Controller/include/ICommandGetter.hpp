
/***
    * this is ICommandGetter
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "ICommand.hpp"
template <typename T>
using Icommand_t =std::shared_ptr<ICommand<T>>;
template <typename T>
class ICommandGetter
{
    private:
    public:
    ICommandGetter()=default;
    virtual Icommand_t<T> GetCommand(std::string CommandName)=0;
    ~ICommandGetter()=default;
};

