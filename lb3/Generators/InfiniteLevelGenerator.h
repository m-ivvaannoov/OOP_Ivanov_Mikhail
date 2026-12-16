#ifndef INFINITE_LEVEL_GENERATOR_H
#define INFINITE_LEVEL_GENERATOR_H

#include "LevelGenerator.h"
#include "ProceduralLevelGenerator.h"

class InfiniteLevelGenerator: public LevelGenerator{
    private:
        ProceduralLevelGenerator procedural_generator;
        int next_level_number;
    public:
        InfiniteLevelGenerator();
        bool generate_next(GameState& state, Robot* previous_player = nullptr, bool preserve_player_statuses = false) override;
        const std::string& get_error() const override;
        bool restore_progress(int levels) override;
};

#endif