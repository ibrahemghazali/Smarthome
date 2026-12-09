
/**
    * this is the source for LedControl
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "LedControl.hpp"

/**
    * @breif: this to turn on the led
    * @param: led_number: the number of the led to turn on
    * @return: RetStatus
*/
RetStatus LedControl::TurnOn(uint8_t ledNumber)
{
    // Implementation for turning on the LED
    if(this->m_commandSender) {
        nlohmann::json payload;
        payload["led_number"] = ledNumber;
        return this->m_commandSender->SendCommand("LEDON", payload);
    }
    else
    {
        return RetStatus::FAILURE;
    }
}

/**
    * @breif: this to turn off the led
    * @param: led_number: the number of the led to turn off
    * @return: RetStatus
*/
RetStatus LedControl::TurnOff(uint8_t ledNumber)
{
    // Implementation for turning off the LED
    if(this->m_commandSender) {
        nlohmann::json payload;
        payload["led_number"] = ledNumber;
        return this->m_commandSender->SendCommand("LEDOFF", payload);
    }
    else
    {
        return RetStatus::FAILURE;
    }
}

/**
    * @breif: this to set the brightness of the led
    * @param: led_number: the number of the led to set the brightness of
    * @param: brightness: the brightness to set
    * @return: RetStatus
*/
RetStatus LedControl::SetBrightness(std::string roomName, uint8_t ledNumber, uint8_t brightness)
{
    // Implementation for setting the brightness of the LED
    if(this->m_commandSender) {
        nlohmann::json payload;
        payload["room_name"] = roomName;
        payload["led_number"] = ledNumber;
        payload["brightness"] = brightness;
        return this->m_commandSender->SendCommand("SET_BRIGHTNESS", payload);
    }
    else
    {
        return RetStatus::FAILURE;
    }
}