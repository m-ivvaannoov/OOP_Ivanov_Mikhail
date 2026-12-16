#include "InfiniteLevelGenerator.h"

InfiniteLevelGenerator::InfiniteLevelGenerator(): next_level_number(1) {}

bool InfiniteLevelGenerator::generate_next(GameState& state, Robot* previous_player, bool preserve_player_statuses){
    if (!this->procedural_generator.generate(state, this->next_level_number, previous_player, preserve_player_statuses)){
        return false;
    }
    this->next_level_number++;
    return true;
}

const std::string& InfiniteLevelGenerator::get_error() const{
    return this->procedural_generator.get_error();
}

bool InfiniteLevelGenerator::restore_progress(int levels){
    if (levels < 0){
        return false;
    }
    this->next_level_number = levels + 1;
    return true;
}