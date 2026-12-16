#include "FixedLevelGenerator.h"

FixedLevelGenerator::FixedLevelGenerator(const std::string& levels){
    this->open(levels);
}

bool FixedLevelGenerator::open(const std::string& levels){
    this->levels_fixed = levels;
    return this->reader.open(levels);
}

const std::string& FixedLevelGenerator::get_error() const{
    return this->reader.get_error();
}

bool FixedLevelGenerator::generate_next(GameState& game_state, Robot* previous_player, bool preserve_player_statuses){
    return this->reader.read_next_level(game_state, previous_player, preserve_player_statuses);
}

bool FixedLevelGenerator::restore_progress(int levels){
    if (levels < 0 || !this->reader.open(this->levels_fixed)){
        return false;
    }
    GameState temp_state(Field(), {0, 0});
    for (int i = 0; i < levels; i++){
        if (!this->reader.read_next_level(temp_state)){
            return false;
        }
    }
    return true;
}