#ifndef DIFFICULTY_H
#define DIFFICULTY_H

#include "Statuses/Status.h"
#include "Statuses/Burning.h"
#include "Statuses/IncreaseAttack.h"
#include "Statuses/Overload.h"
#include "Statuses/Shield.h"
#include "Statuses/Slowdown.h"

#include <memory>
#include <random>
#include <string>
#include <vector>
#include <algorithm>

enum class DifficultyLevel{
    Easy = 0,
    Normal = 1,
    Hard = 2
};

enum class DifficultyModifier{
    OneAbilityPerTurn = 0,
    RandomStatusEachTurn = 1,
    KeepStatusesBetweenLevels = 2,
    DisableAbilityUpgrades = 3
};

class Difficulty{
    private:
        DifficultyLevel level;
        std::vector<DifficultyModifier> modifiers;
        std::mt19937 engine;
    public:
        Difficulty();

        void configure(DifficultyLevel level);
        void restore(int level, std::vector<int>& modifier_ids);
        int get_difficulty_level() const;
        float get_enemy_multiplier() const;
        bool has_modifier(DifficultyModifier modifier) const;
        std::vector<int> get_modifier_ids() const;
        std::string get_description() const;
        std::unique_ptr<Status> create_random_status();
};

#endif
