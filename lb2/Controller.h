#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <iostream>

enum class Action {
    MoveUp,
    MoveDown,
    MoveLeft,
    MoveRight,
    Skip,
    Ability,
    Exit,
    Invalid
};

class Controller{
    public:
        Action get_action();
};

#endif