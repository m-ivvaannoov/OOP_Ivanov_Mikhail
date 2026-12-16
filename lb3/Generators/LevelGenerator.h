#ifndef LEVEL_GENERATOR_H
#define LEVEL_GENERATOR_H

#include "../GameState.h"

class LevelGenerator{
    public:
        virtual ~LevelGenerator() = default;
        virtual bool generate_next(GameState& state, Robot* previous_player = nullptr, bool preserve_player_statuses = false) = 0;
        virtual const std::string& get_error() const = 0;
        virtual bool restore_progress(int levels) = 0;
};

#endif