#include "IncreaseAttack.h"

IncreaseAttack::IncreaseAttack(int duration): boost{10}, turns_left{duration} {}

std::string IncreaseAttack::get_name() const{
    return "IncreaseAttack";
}

void IncreaseAttack::turn_end(){
    turns_left--;
}

int IncreaseAttack::attack_increase(){
    return this->boost;
}

bool IncreaseAttack::is_complete() const{
    return turns_left <= 0;
}

bool IncreaseAttack::merge_status(Status& other_status){
    IncreaseAttack* other = dynamic_cast<IncreaseAttack*>(&other_status);
    if (other != nullptr){
        this->turns_left += other->turns_left;
        return true;
    }
    return false;
}

int IncreaseAttack::get_save_value() const{
    return this->turns_left;
}