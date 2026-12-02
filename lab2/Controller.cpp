#include "Controller.h"

Action Controller::get_action(){
    char key;
    std::cin >> key;
    
    switch(key){
        case 'W':
        case 'w':
            return Action::MoveUp;
        case 'S':
        case 's':
            return Action::MoveDown;
        case 'A':
        case 'a':
            return Action::MoveLeft;
        case 'D':
        case 'd':
            return Action::MoveRight;
        case 'T':
        case 't':
            return Action::Skip;
        case 'U':
        case 'u':
            return Action::Ability;
        case 'I':
        case 'i':
            return Action::Inventory;
        case 'V':
        case 'v':
            return Action::ChangeMode;
        case 'L':
        case 'l':
            return Action::Exit;
        default:
            return Action::Invalid;
    }
}