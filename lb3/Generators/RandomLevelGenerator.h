#ifndef RANDOM_LEVEL_GENERATOR_H
#define RANDOM_LEVEL_GENERATOR_H

#include "LevelGenerator.h"
#include "ProceduralLevelGenerator.h"

#include <string>

template <int N>
class RandomLevelGenerator: public LevelGenerator{
    private:
        ProceduralLevelGenerator procedural_generator;
        int generated_levels = 0;
    public:
        RandomLevelGenerator();
        bool generate_next(GameState& state, Robot* previous_player = nullptr, bool preserve_player_statuses = false) override;
        const std::string& get_error() const override;
        bool restore_progress(int levels) override;
        int get_generated_levels() const;
};

#endif