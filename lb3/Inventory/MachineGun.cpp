#include "MachineGun.h"

MachineGun::MachineGun() {}

std::string MachineGun::get_name() const{
    return "MachineGun";
}

void MachineGun::use(Robot& user){
    user.add_status(std::make_unique<IncreaseAttack>(3));
}