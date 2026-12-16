#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "Command.h"

#include <iostream>
#include <fstream>
#include <string>
#include <set>
#include <map>
#include <limits>

class Controller{
    private:
        std::map<char, CommandType> controls;
        bool used_default = false;
    public:
        Controller(const std::string& settings = "settings.txt");
        Command get_command();
        int get_number();
        bool load_controls(const std::string& settings);
        void set_default();
        bool used_default_controls();
};

#endif