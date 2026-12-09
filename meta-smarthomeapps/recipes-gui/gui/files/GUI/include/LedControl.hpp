
/***
    * this is LedControl
    * @breif:
    * @author: Ibraheem Tarek

*/
#pragma once
#include "ICommandSender.hpp"
class LedControl
{
    private:
    std::shared_ptr<ICommandSender> m_commandSender;
    public:
    LedControl(std::shared_ptr<ICommandSender> commandSender):m_commandSender(commandSender) {};  
    RetStatus TurnOn(uint8_t ledNumber);
    RetStatus TurnOff(uint8_t ledNumber);
    RetStatus SetBrightness(std::string roomName, uint8_t ledNumber, uint8_t brightness);
    ~LedControl()=default;
};

