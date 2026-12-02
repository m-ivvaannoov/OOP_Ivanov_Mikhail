#include "Wrench.h"

Wrench::Wrench() {}

std::string Wrench::get_name() const{
    return "Wrench";
}

void Wrench::use(Robot& user){
    user.heal(30);
}