#include "Teleportation.h"

Teleportation::Teleportation(): energy_cost{30} {}

std::string Teleportation::get_name() const{
    return "Teleportation";
}

int Teleportation::get_energy_cost() const{
    return this->energy_cost;
}

bool Teleportation::has_game_state() const{
    return true;
}

bool Teleportation::has_target() const{
    return true;
}

bool Teleportation::can_use(Robot& user, GameState& game_state, std::pair<int, int> target_pos) const{
    if (user.get_energy() >= this->energy_cost){
        if (game_state.get_distance(game_state.get_robot_pos(&user), target_pos) <= 5){
            if (game_state.get_field().can_move_to(target_pos)){
                return true;
            }
        }
    }
    return false;
}

void Teleportation::use_ability(Robot& user, GameState& game_state, std::pair<int, int> target_pos){
    game_state.move_robot(&user, target_pos);
    user.spend_energy(this->energy_cost);
}

void Teleportation::upgrade(){
    this->energy_cost = std::max(3, energy_cost - 5);
}

int Teleportation::get_save_value() const{
    return this->energy_cost;
}