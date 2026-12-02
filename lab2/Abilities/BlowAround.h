#ifndef BLOWAROUND_H
#define BLOWAROUND_H

#include "Ability.h"
#include "../Statuses/Overload.h"

#include "../Robot.h"
#include "../GameState.h"

class BlowAround: public Ability{
    private:
        int attack;
        int energy_cost;
        int radius;
    public:
        BlowAround();
        std::string get_name() const override;
        int get_energy_cost() const override;
        bool has_target() const override;
        bool can_use(Robot& user, GameState& game_state, std::pair<int, int> target_pos) const override;
        void use_ability(Robot& user, GameState& game_state, std::pair<int, int> target_pos) override;
        void upgrade() override;    
};

#endif