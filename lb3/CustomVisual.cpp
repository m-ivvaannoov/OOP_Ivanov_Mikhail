#include "CustomVisual.h"

CustomVisual::CustomVisual(const std::string& visual){
    int style_count = int(DisplayEntity::Unknown) + 1;
    this->styles.resize(style_count);
    this->valid = this->load(visual);
}

bool CustomVisual::parse_entity(const std::string& name,DisplayEntity& entity) const{
    if (name == "EMPTY") entity = DisplayEntity::Empty;
    else if (name == "BLOCKED") entity = DisplayEntity::Blocked;
    else if (name == "SLOWING2") entity = DisplayEntity::Slowing2;
    else if (name == "SLOWING3") entity = DisplayEntity::Slowing3;
    else if (name == "PLAYER") entity = DisplayEntity::Player;
    else if (name == "ENEMY") entity = DisplayEntity::Enemy;
    else if (name == "FACTORY") entity = DisplayEntity::Factory;
    else if (name == "BROKEN_FACTORY") entity = DisplayEntity::BrokenFactory;
    else if (name == "ENEMY_HIGHLIGHT") entity = DisplayEntity::EnemyHighlight;
    else if (name == "BLOCKED_HIGHLIGHT") entity = DisplayEntity::BlockedHighlight;
    else if (name == "STATUS_HIGHLIGHT") entity = DisplayEntity::StatusHighlight;
    else if (name == "UNKNOWN") entity = DisplayEntity::Unknown;
    else return false;
    return true;
}

bool CustomVisual::parse_color(const std::string& name, ConsoleColor& color) const{
    if (name == "DEFAULT") color = ConsoleColor::Default;
    else if (name == "BLACK") color = ConsoleColor::Black;
    else if (name == "RED") color = ConsoleColor::Red;
    else if (name == "GREEN") color = ConsoleColor::Green;
    else if (name == "YELLOW") color = ConsoleColor::Yellow;
    else if (name == "BLUE") color = ConsoleColor::Blue;
    else if (name == "MAGENTA") color = ConsoleColor::Magenta;
    else if (name == "CYAN") color = ConsoleColor::Cyan;
    else if (name == "WHITE") color = ConsoleColor::White;
    else if (name == "BRIGHT_BLACK") color = ConsoleColor::BrightBlack;
    else if (name == "BRIGHT_RED") color = ConsoleColor::BrightRed;
    else if (name == "BRIGHT_GREEN") color = ConsoleColor::BrightGreen;
    else if (name == "BRIGHT_YELLOW") color = ConsoleColor::BrightYellow;
    else if (name == "BRIGHT_BLUE") color = ConsoleColor::BrightBlue;
    else if (name == "BRIGHT_MAGENTA") color = ConsoleColor::BrightMagenta;
    else if (name == "BRIGHT_CYAN") color = ConsoleColor::BrightCyan;
    else if (name == "BRIGHT_WHITE") color = ConsoleColor::BrightWhite;
    else return false;
    return true;
}

bool CustomVisual::load(const std::string& visual){
    std::ifstream file(visual);
    if (!file.is_open()){
        this->error = "Cannot open file: " + visual;
        return false;
    }

    RenderStyles new_styles(this->styles.size());
    std::vector<bool> assigned(this->styles.size(), false);
    std::string line;
    int line_number = 0;

    while (std::getline(file, line)){
        line_number++;
        int comment_pos = line.find(';');
        if (comment_pos != std::string::npos){
            line.erase(comment_pos);
        }
        std::istringstream stream(line);
        std::string entity_name;
        std::string symbol_name;
        std::string color_name;
        std::string extra;
        if (!(stream >> entity_name)){
            continue;
        }

        if (!(stream >> symbol_name >> color_name) || (stream >> extra)){
            this->error = "Invalid line " + std::to_string(line_number) + ": expected ENTITY SYMBOL COLOR.";

            return false;
        }
        DisplayEntity entity;
        if (!this->parse_entity(entity_name, entity)){
            this->error = "Unknown entity at line " + std::to_string(line_number) + ": " + entity_name;
            return false;
        }

        int index = int(entity);
        if (assigned[index]){
            this->error = "Duplicate entity at line " + std::to_string(line_number) + ": " + entity_name;
            return false;
        }
        if (symbol_name.size() != 1){
            this->error = "Invalid symbol at line " + std::to_string(line_number) + ": expected one character.";
            return false;
        }

        ConsoleColor color;
        if (!this->parse_color(color_name, color)){
            this->error = "Unknown color at line " + std::to_string(line_number) + ": " + color_name;
            return false;
        }
        new_styles[index] = {symbol_name[0], color};
        assigned[index] = true;
    }
    if (file.bad()){
        this->error = "Error while reading visualization file.";
        return false;
    }

    for (int i = 0; i < assigned.size(); i++){
        if (!assigned[i]){
            this->error = "Visualization file is incomplete.";
            return false;
        }
    }
    this->styles = std::move(new_styles);
    this->error.clear();
    return true;
}

RenderStyle CustomVisual::get_style(DisplayEntity entity) const{
    std::size_t index = static_cast<std::size_t>(entity);
    if (!this->valid || index >= this->styles.size()){
        return {'?', ConsoleColor::Default};
    }
    return this->styles[index];
}

bool CustomVisual::is_valid() const{
    return this->valid;
}

std::string CustomVisual::get_error() const{
    return this->error;
}