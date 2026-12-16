#include "Overload.h"

Overload::Overload(): active{true} {}

std::string Overload::get_name() const{
    return "Overload";
}

bool Overload::blocking_use_ability(){
    if (active){
        active = false;
        return true;
    }
    return false;
}

bool Overload::is_complete() const{
    return !active;
}

bool Overload::merge_status(Status& other_status){
    Overload* other = dynamic_cast<Overload*>(&other_status);
    if (other != nullptr){
        return true;
    }
    return false;
}

int Overload::get_save_value() const{
    return (this->active ? 1 : 0);
}