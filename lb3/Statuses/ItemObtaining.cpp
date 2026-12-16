#include "ItemObtaining.h"

ItemObtaining::ItemObtaining() {}

std::string ItemObtaining::get_name() const{
    return "ItemObtaining";
}

bool ItemObtaining::take_something(){
    return true;
}

bool ItemObtaining::is_complete() const{
    return true;
}

bool ItemObtaining::merge_status(Status& other_status){
    return false;
}

int ItemObtaining::get_save_value() const{
    return 0;
}