#include "Controller.h"

Controller::Controller(const std::string& file){
    if (!load_controls(file)){
        set_default();
    }
}

void Controller::set_default(){
    controls = {
    {'W', CommandType::MoveUp},
    {'S', CommandType::MoveDown},
    {'A', CommandType::MoveLeft},
    {'D', CommandType::MoveRight},
    {'T', CommandType::Skip},
    {'U', CommandType::Ability},
    {'I', CommandType::Inventory},
    {'V', CommandType::ChangeMode},
    {'P', CommandType::Save},
    {'O', CommandType::Load},
    {'L', CommandType::Exit},
    };
    this->used_default = true;
}

bool Controller::used_default_controls(){
    return used_default;
}

bool Controller::load_controls(const std::string& settings){
    std::ifstream file(settings);
    if (!file.is_open()){
        return false;
    }
    std::map<char, CommandType> new_controls;
    std::set<CommandType> added_commands;
    std::string command;
    std::string key;
    while (file >> command >> key){
        if (key.size() != 1){
            return false;
        }
        char control = std::toupper(key[0]);
        CommandType type;

        if (command == "MoveUp") type = CommandType::MoveUp;
        else if (command == "MoveDown") type = CommandType::MoveDown;
        else if (command == "MoveLeft") type = CommandType::MoveLeft;
        else if (command == "MoveRight") type = CommandType::MoveRight;
        else if (command == "Skip") type = CommandType::Skip;
        else if (command == "Ability") type = CommandType::Ability;
        else if (command == "Inventory") type = CommandType::Inventory;
        else if (command == "ChangeMode") type = CommandType::ChangeMode;
        else if (command == "Save") type = CommandType::Save;
        else if (command == "Load") type = CommandType::Load;
        else if (command == "Exit") type = CommandType::Exit;
        else return false;
        
        if (new_controls.count(control) || added_commands.count(type)){
            return false;
        }
        new_controls[control] = type;
        added_commands.insert(type);
    }
    if (!file.eof() || added_commands.size() != 11){
        return false;
    }
    this->controls = new_controls;
    return true;
}

Command Controller::get_command(){
    char key;
    std::cin >> key;
    key = std::toupper(key);
    auto com = controls.find(key);
    if (com != controls.end()){
        return Command(com->second);
    }
    return Command(CommandType::Invalid);
}

int Controller::get_number(){
    int number;
    if (!(std::cin >> number)){
        if (std::cin.eof()){
            return 0;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;
    }
    return number;
}