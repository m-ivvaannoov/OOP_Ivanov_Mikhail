#ifndef ABILITY_H
#define ABILITY_H

#include <string>
#include <utility>

#include "../Statuses/Status.h"

class Robot;
class GameState;

class Ability{
    public:
        virtual ~Ability() = default;
        virtual std::string get_name() const = 0;
        virtual int get_energy_cost() const = 0;
        virtual bool has_game_state() const = 0;
        virtual bool has_target() const = 0;
        virtual int get_save_value() const = 0;

        virtual bool can_use(Robot& user) const {return false;};
        virtual bool can_use(Robot& user, GameState& game_state) const {return false;};
        virtual bool can_use(Robot& user, GameState& game_state, std::pair<int, int> target_pos) const {return false;};
        virtual void use_ability(Robot& user) {};
        virtual void use_ability(Robot& user, GameState& game_state) {};
        virtual void use_ability(Robot& user, GameState& game_state, std::pair<int, int> target_pos) {};

        virtual void upgrade() = 0;
};

#endif