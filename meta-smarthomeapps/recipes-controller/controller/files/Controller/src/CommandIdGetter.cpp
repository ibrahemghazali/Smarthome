
/**
    * this is the source for CommandIdGetter
    * @breif:
    * @author: Ibraheem Tarek
*/

#include "CommandIdGetter.hpp"

/**
    * @breif: function to return the command id 
    * @param:string of the command name
    * @return: COMMAND_ID enum value
*/
 COMMAND_ID CommandIdGetter::GetCommandId(std::string command_name) 
{

    if(this->commandIdMap.find(command_name)==this->commandIdMap.end())
    {
        return COMMAND_ID::INVALID_COMMAND;
    }
    else
    {
        return this->commandIdMap.at(command_name);
    }

}

/**
 * @brief: this function returns the command name string for a given COMMAND_ID
 * @param: COMMAND_ID enum value
 * @ret:string name of the command
 */
std::string CommandIdGetter::GetCommand(COMMAND_ID command_id)
{

    for (const auto& pair : commandIdMap) {
        if (pair.second == command_id) {
            return pair.first;
        }
    }
    return "";
}