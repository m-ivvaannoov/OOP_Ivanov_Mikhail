#include "LongStrike.h"

LongStrike::LongStrike(): attack{15}, energy_cost{20} {}

std::string LongStrike::get_name() const{
    return "LongStrike";
}

int LongStrike::get_energy_cost() const{
    return this->energy_cost;
}

bool LongStrike::has_game_state() const{
    return true;
}

bool LongStrike::has_target() const{
    return true;
}

bool LongStrike::can_use(Robot& user, GameState& game_state, std::pair<int, int> target_pos) const{
    if (user.get_energy() >= this->energy_cost){
        if (&user != game_state.get_robot(target_pos)){
            if (game_state.get_distance(game_state.get_robot_pos(&user), target_pos) <= 3){
                return true;
            }
        }
    }
    return false;
}

void LongStrike::use_ability(Robot& user, GameState& game_state, std::pair<int, int> target_pos){
    Robot* target = game_state.get_robot(target_pos);
    if (target != nullptr){
        target->take_damage(this->attack);
        target->add_status(std::make_unique<Burning>(2));
    }
    user.spend_energy(this->energy_cost);
}

void LongStrike::upgrade(){
    this->attack += 10;
}

int LongStrike::get_save_value() const{
    return this->attack;
}