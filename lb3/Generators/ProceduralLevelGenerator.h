#ifndef PROCEDURAL_LEVEL_GENERATOR_H
#define PROCEDURAL_LEVEL_GENERATOR_H

#include "../GameState.h"
#include "LevelBuilder.h"

class ProceduralLevelGenerator{
    private:
        std::mt19937 engine;
        std::string error;
    public:
        ProceduralLevelGenerator();
        int random_int(int minimum, int maximum);
        bool place_factory(LevelBuilder& builder, int width, int height);
        bool place_enemy(LevelBuilder& builder, EnemyTier tier, int width, int height);
        bool generate(GameState& final_state, int level_number, Robot* previous_player = nullptr, bool preserve_player_statuses = false);
        const std::string& get_error() const;
};

#endif