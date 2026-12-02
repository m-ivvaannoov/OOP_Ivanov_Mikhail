#include "BlowAround.h"

BlowAround::BlowAround(): attack{20}, energy_cost{20}, radius{1} {}

std::string BlowAround::get_name() const{
    return "BlowAround";
}

int BlowAround::get_energy_cost() const{
    return this->energy_cost;
}

bool BlowAround::has_target() const{
    return false;
}

bool BlowAround::can_use(Robot& user, GameState& game_state, std::pair<int, int> target_pos) const{
    return user.get_energy() >= this->energy_cost;
}

void BlowAround::use_ability(Robot& user, GameState& game_state, std::pair<int, int> target_pos){
    auto& robots = game_state.get_robots();
    auto& robot_positions = game_state.get_robot_positions();
    auto user_position = game_state.get_robot_pos(&user);
    
    for (int i = 0; i < robots.size(); i++){
        if (&robots[i] != &user){
            if (game_state.get_distance(user_position, robot_positions[i]) == this->radius){
                robots[i].take_damage(attack);
                robots[i].add_status(std::make_unique<Overload>());
                if (!robots[i].is_alive()){
                    user.increase_exp();
                }
            }
        }
    }
    user.spend_energy(this->energy_cost);
}

void BlowAround::upgrade(){
    this->radius++;
}