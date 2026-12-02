#ifndef MACHINEGUN_H
#define MACHINEGUN_H

#include "Item.h"
#include "../Robot.h"
#include "../Statuses/IncreaseAttack.h"

class MachineGun: public Item{
    public:
        MachineGun();
        virtual std::string get_name() const override;
        virtual void use(Robot& user) override;
};

#endif