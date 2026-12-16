#ifndef FIXED_LEVEL_GENERATOR_H
#define FIXED_LEVEL_GENERATOR_H

#include "LevelGenerator.h"
#include "LevelReader.h"

#include <string>

class FixedLevelGenerator: public LevelGenerator{
    private:
        LevelReader reader;
        std::string levels_fixed;
    public:
        FixedLevelGenerator(const std::string& levels = "Generators/levels.txt");
        bool open(const std::string& levels);
        const std::string& get_error() const override;
        bool generate_next(GameState& state, Robot* previous_player = nullptr, bool preserve_player_statuses = false) override;
        bool restore_progress(int levels) override;
};

#endif