#include "Healing.h"

Healing::Healing(): heal_amount{20}, energy_cost{10} {}

std::string Healing::get_name() const{
    return "Healing";
}

int Healing::get_energy_cost() const{
    return this->energy_cost;
}

bool Healing::has_game_state() const{
    return false;
}

bool Healing::has_target() const{
    return false;
}

bool Healing::can_use(Robot& user) const{
    return user.get_energy() >= this->energy_cost && user.get_hp() < user.get_max_hp();
}

void Healing::use_ability(Robot& user){
    int surplus = user.get_hp() + heal_amount - user.get_max_hp();
    if (surplus > 0){
        user.add_status(std::make_unique<Shield>(surplus));
    }
    user.heal(heal_amount);
    user.spend_energy(this->energy_cost);
}

void Healing::upgrade(){
    this->heal_amount += 15;
}

int Healing::get_save_value() const{
    return this->heal_amount;
}