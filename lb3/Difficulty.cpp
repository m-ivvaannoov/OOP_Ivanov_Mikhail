#include "Difficulty.h"

Difficulty::Difficulty(): level(DifficultyLevel::Easy), engine(std::random_device{}()) {}

void Difficulty::configure(DifficultyLevel level){
    this->level = level;
    this->modifiers.clear();
    std::vector<DifficultyModifier> available = {
        DifficultyModifier::OneAbilityPerTurn,
        DifficultyModifier::RandomStatusEachTurn,
        DifficultyModifier::KeepStatusesBetweenLevels,
        DifficultyModifier::DisableAbilityUpgrades
    };
    std::shuffle(available.begin(), available.end(), this->engine);

    int modifier_count = 0;
    if (level == DifficultyLevel::Normal) modifier_count = 1;
    else if (level == DifficultyLevel::Hard) modifier_count = 2;
    this->modifiers.assign(available.begin(), available.begin() + modifier_count);
}

void Difficulty::restore(int level, std::vector<int>& modifier_ids){
    this->level = DifficultyLevel(level);
    this->modifiers.clear();
    for (int id: modifier_ids){
        this->modifiers.push_back(DifficultyModifier(id));
    }
}

int Difficulty::get_difficulty_level() const{
    return (int)this->level;
}

float Difficulty::get_enemy_multiplier() const{
    switch (this->level){
        case DifficultyLevel::Easy: return 1.0;
        case DifficultyLevel::Normal: return 1.5;
        case DifficultyLevel::Hard: return 2.0;
    }
    return 1.0;
}

bool Difficulty::has_modifier(DifficultyModifier modifier) const{
    return std::find(this->modifiers.begin(), this->modifiers.end(), modifier) != this->modifiers.end();
}

std::vector<int> Difficulty::get_modifier_ids() const{
    std::vector<int> result;
    for (DifficultyModifier modifier: this->modifiers){
        result.push_back(int(modifier));
    }
    return result;
}

std::string Difficulty::get_description() const{
    std::string result = "Difficulty: ";

    switch (this->level){
        case DifficultyLevel::Easy:
            result += "Easy";
            break;
        case DifficultyLevel::Normal:
            result += "Normal";
            break;
        case DifficultyLevel::Hard:
            result += "Hard";
            break;
    }

    if (this->modifiers.empty()){
        result += "\nModifiers: none.\n";
        return result;
    }

    result += "\nRandom modifiers:\n";

    for (DifficultyModifier modifier: this->modifiers){
        switch (modifier){
            case DifficultyModifier::OneAbilityPerTurn:
                result += "- Only one ability use per player turn.\n";
                break;
            case DifficultyModifier::RandomStatusEachTurn:
                result += "- A random status is applied to the player each turn.\n";
                break;
            case DifficultyModifier::KeepStatusesBetweenLevels:
                result += "- Player statuses remain when changing levels.\n";
                break;
            case DifficultyModifier::DisableAbilityUpgrades:
                result += "- Abilities cannot be upgraded on rank up.\n";
                break;
        }
    }

    return result;
}

std::unique_ptr<Status> Difficulty::create_random_status(){
    std::uniform_int_distribution<int> distribution(0, 3);
    switch (distribution(this->engine)){
        case 0: return std::make_unique<Slowdown>(1);
        case 1: return std::make_unique<Overload>();
        case 2: return std::make_unique<Burning>(3);
        case 3: return std::make_unique<Shield>(15);
    }
    return nullptr;
}