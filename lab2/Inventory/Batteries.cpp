#include "Batteries.h"

Batteries::Batteries() {}

std::string Batteries::get_name() const{
    return "Batteries";
}

void Batteries::use(Robot& user){
    user.restore_energy(20);
}