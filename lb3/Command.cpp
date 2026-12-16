#include "Command.h"

Command::Command(CommandType type): type(type){}

CommandType Command::get_type() const{
    return type;
}