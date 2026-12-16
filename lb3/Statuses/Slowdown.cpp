#include "Slowdown.h"

Slowdown::Slowdown(int duration): turns_left{duration} {}

std::string Slowdown::get_name() const{
    return "Slowdown";
}

void Slowdown::turn_end(){
    turns_left--;
}

bool Slowdown::movement_restriction(){
    return true;
}

bool Slowdown::is_complete() const{
    return turns_left <= 0;
}

bool Slowdown::merge_status(Status& other_status){
    Slowdown* other = dynamic_cast<Slowdown*>(&other_status);
    if (other != nullptr){
        this->turns_left += other->turns_left;
        return true;
    }
    return false;
}

int Slowdown::get_save_value() const{
    return this->turns_left;
}