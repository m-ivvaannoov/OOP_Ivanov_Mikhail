#include "RandomLevelGenerator.h"

template <int N>
RandomLevelGenerator<N>::RandomLevelGenerator() {}

template <int N>
int RandomLevelGenerator<N>::get_generated_levels() const{
    return this->generated_levels;
}

template <int N>
bool RandomLevelGenerator<N>::generate_next(GameState& state, Robot* previous_player, bool preserve_player_statuses){
        if (this->generated_levels >= N){
            return false;
        }
        int next_level = this->generated_levels + 1;
        if (!this->procedural_generator.generate(state, next_level, previous_player, preserve_player_statuses)){
            return false;
        }
        this->generated_levels++;
        return true;
    }

template <int N>
const std::string& RandomLevelGenerator<N>::get_error() const{
    return this->procedural_generator.get_error();
}

template <int N>
bool RandomLevelGenerator<N>::restore_progress(int levels){
    if (levels < 0 || levels > N){
        return false;
    }
    this->generated_levels = levels;
    return true;
}

template class RandomLevelGenerator<8>;