#ifndef BATTERIES_H
#define BATTERIES_H

#include "Item.h"
#include "../Robot.h"

class Batteries: public Item{
    public:
        Batteries();
        virtual std::string get_name() const override;
        virtual void use(Robot& user) override;
};

#endif