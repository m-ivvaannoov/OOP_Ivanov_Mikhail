#include "LevelReader.h"

#include <sstream>

LevelReader::LevelReader(): levels_remaining(0), line_number(0){}

const std::string& LevelReader::get_error() const{
    return this->error;
}
int LevelReader::get_levels_remaining() const{
    return this->levels_remaining;
}

void LevelReader::set_error(const std::string& message){
    this->error = "Line " + std::to_string(this->line_number) + ": " + message;
}

bool LevelReader::read_data_line(std::string& line){
    while (std::getline(this->file, line)){
        this->line_number++;
        const std::size_t comment = line.find(';');
        if (comment != std::string::npos){
            line.erase(comment);
        }

        const std::size_t first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos){
            continue;
        }
        const std::size_t last = line.find_last_not_of(" \t\r\n");
        line = line.substr(first, last - first + 1);
        return true;
    }
    return false;
}

bool LevelReader::open(const std::string& file_name){
    this->file.close();
    this->file.clear();
    this->line_number = 0;
    this->levels_remaining = 0;
    this->error.clear();
    this->file.open(file_name);
    if (!this->file.is_open()){
        this->error = "Cannot open level file: " + file_name;
        return false;
    }

    std::string line;
    if (!this->read_data_line(line)){
        this->set_error("Missing LEVELS header");
        return false;
    }

    std::istringstream input(line);
    std::string command;
    std::string extra;
    if (!(input >> command >> this->levels_remaining) || command != "LEVELS"){
        if ((input >> extra) || this->levels_remaining <= 0){
            this->set_error("Expected: LEVELS <positive number>");
            this->levels_remaining = 0;
            return false;
        }
    }
    return true;
}

bool LevelReader::read_count(const std::string& expected_command, int& count){
    std::string line;
    if (!this->read_data_line(line)){
        this->set_error("Unexpected end of file while reading " + expected_command);
        return false;
    }

    std::istringstream input(line);
    std::string command;
    std::string extra;
    if (!(input >> command >> count) || command != expected_command){
        if ((input >> extra) || count < 0){
            this->set_error("Expected: " + expected_command + " <non-negative number>");
            return false;
        }
    }
    return true;
}

bool LevelReader::read_enemy(LevelBuilder& builder){
    std::string line;
    if (!this->read_data_line(line)){
        this->set_error("Unexpected end of file while reading enemy");
        return false;
    }

    std::istringstream input(line);
    std::string command;
    std::string extra;
    int x = 0;
    int y = 0;
    if (!(input >> command >> x >> y) || (input >> extra)){
        this->set_error("Expected: TIERLOW/TIERMID/TIERHIGH x y");
        return false;
    }

    EnemyTier tier;
    if (command == "TIERLOW") tier = EnemyTier::TierLow;
    else if (command == "TIERMID") tier = EnemyTier::TierMid;
    else if (command == "TIERHIGH") tier = EnemyTier::TierHigh;
    else{
        this->set_error("Unknown enemy tier: " + command);
        return false;
    }

    if (!builder.add_enemy(tier, x, y)){
        this->set_error("Enemy position is invalid, blocked or occupied");
        return false;
    }
    return true;
}

bool LevelReader::read_factory(LevelBuilder& builder){
    std::string line;
    if (!this->read_data_line(line)){
        this->set_error("Unexpected end of file while reading factory");
        return false;
    }

    std::istringstream input(line);
    std::string command;
    std::string extra;
    int x = 0;
    int y = 0;
    if (!(input >> command >> x >> y) || command != "FACTORY" || (input >> extra)){
        this->set_error("Expected: FACTORY x y");
        return false;
    }

    if (!builder.add_factory(x, y)){
        this->set_error("Factory 2x2 area is outside the field, blocked or occupied");
        return false;
    }
    return true;
}

bool LevelReader::read_next_level(GameState& final_state, Robot* previous_player, bool preserve_player_statuses){
    this->error.clear();
    if (this->levels_remaining <= 0){
        return false;
    }
    if (!this->file.is_open()){
        this->error = "LevelReader is not open";
        return false;
    }

    std::string line;
    if (!this->read_data_line(line) || line != "LEVEL"){
        this->set_error("Expected LEVEL");
        return false;
    }

    if (!this->read_data_line(line)){
        this->set_error("Missing MAP declaration");
        return false;
    }

    std::istringstream map_input(line);
    std::string command;
    std::string extra;
    int width = 0;
    int height = 0;
    if (!(map_input >> command >> width >> height) || command != "MAP"){
        if ((map_input >> extra) || width <= 0 || height <= 0){
            this->set_error("Expected: MAP <width> <height>");
            return false;
        }
    }

    LevelBuilder builder(final_state);
    if (!builder.begin_level(width, height, previous_player, preserve_player_statuses)){
        this->set_error(builder.get_error());
        return false;
    }
    if (builder.get_width() != width || builder.get_height() != height){
        this->set_error("MAP dimensions exceed the supported Field dimensions");
        return false;
    }

    for (int y = 0; y < height; y++){
        if (!this->read_data_line(line)){
            this->set_error("Unexpected end of file inside MAP");
            return false;
        }
        if (!builder.set_row(y, line)){
            this->set_error(builder.get_error());
            return false;
        }
    }

    if (!this->read_data_line(line)){
        this->set_error("Missing PLAYER declaration");
        return false;
    }
    std::istringstream player_input(line);
    int player_x = 0;
    int player_y = 0;
    if (!(player_input >> command >> player_x >> player_y) || command != "PLAYER"){
        if ((player_input >> extra)){
            this->set_error("Expected: PLAYER x y");
            return false;
        }
    }
    if (!builder.set_player_position(player_x, player_y)){
        this->set_error(builder.get_error());
        return false;
    }

    int enemy_count = 0;
    if (!this->read_count("ENEMIES", enemy_count) || enemy_count == 0){
        if (this->error.empty()){
            this->set_error("A level must contain at least one enemy");
        }
        return false;
    }
    for (int i = 0; i < enemy_count; i++){
        if (!this->read_enemy(builder)){
            return false;
        }
    }

    int factory_count = 0;

    if (!this->read_count("FACTORIES", factory_count)){
        return false;
    }
    for (int i = 0; i < factory_count; i++){
        if (!this->read_factory(builder)){
            return false;
        }
    }

    if (!this->read_data_line(line) || line != "END"){
        this->set_error("Expected END after factories");
        return false;
    }
    if (!builder.finish_level()){
        this->set_error(builder.get_error());
        return false;
    }
    this->levels_remaining--;
    return true;
}