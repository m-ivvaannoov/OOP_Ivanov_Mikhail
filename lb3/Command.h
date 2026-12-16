#ifndef COMMAND_H
#define COMMAND_H

enum class CommandType{
    MoveUp,
    MoveDown,
    MoveLeft,
    MoveRight,
    Skip,
    Ability,
    Inventory,
    ChangeMode,
    Save,
    Load,
    Exit,
    Invalid
};

class Command{
    private:
        CommandType type;
    public:
        Command(CommandType type);
        CommandType get_type() const;
};

#endif