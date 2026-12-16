#include "Burning.h"

Burning::Burning(int duration): turns_left{duration}, damage{5} {}

std::string Burning::get_name() const{
    return "Burning";
}

int Burning::turn_start_damage(){
    if (turns_left <= 0){
        return 0;
    }
    turns_left--;
    return damage;
}

bool Burning::is_complete() const{
    return turns_left <= 0;
}

bool Burning::merge_status(Status& other_status){
    Burning* other = dynamic_cast<Burning*>(&other_status);
    if (other != nullptr){
        this->turns_left += other->turns_left;
        return true;
    }
    return false;
}

int Burning::get_save_value() const{
    return this->turns_left;
}