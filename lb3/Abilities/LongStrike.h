#ifndef LONGSTRIKE_H
#define LONGSTRIKE_H

#include "Ability.h"
#include "../Statuses/Burning.h"

#include "../Robot.h"
#include "../GameState.h"

class LongStrike: public Ability{
    private:
        int attack;
        int energy_cost;
    public:
        LongStrike();
        std::string get_name() const override;
        int get_energy_cost() const override;
        bool has_game_state() const override;
        bool has_target() const override;
        bool can_use(Robot& user, GameState& game_state, std::pair<int, int> target_pos) const override;
        void use_ability(Robot& user, GameState& game_state, std::pair<int, int> target_pos) override;
        void upgrade() override;
        int get_save_value() const override;
};

#endif