#ifndef HEALING_H
#define HEALING_H

#include "Ability.h"
#include "../Statuses/Shield.h"

#include "../Robot.h"
#include "../GameState.h"

class Healing: public Ability{
    private:
        int heal_amount;
        int energy_cost;
    public:
        Healing();
        std::string get_name() const override;
        int get_energy_cost() const override;
        bool has_target() const override;
        bool can_use(Robot& user, GameState& game_state, std::pair<int, int> target_pos) const override;
        void use_ability(Robot& user, GameState& game_state, std::pair<int, int> target_pos) override;
        void upgrade() override;    
};

#endif