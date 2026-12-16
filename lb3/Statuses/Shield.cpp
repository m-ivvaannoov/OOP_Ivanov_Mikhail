#include "Shield.h"

Shield::Shield(int shield_durability): shield_points{std::max(shield_durability, 1)} {}

std::string Shield::get_name() const{
    return "Shield";
}

int Shield::damage_processing(int damage){
    int taken_damage = std::min(this->shield_points, damage);
    this->shield_points -= taken_damage;
    return damage - taken_damage;
}

bool Shield::is_complete() const{
    return shield_points <= 0;
}

bool Shield::merge_status(Status& other_status){
    Shield* other = dynamic_cast<Shield*>(&other_status);
    if (other != nullptr){
        this->shield_points += other->shield_points;
        return true;
    }
    return false;
}

int Shield::get_save_value() const{
    return this->shield_points;
}