#ifndef WRENCH_H
#define WRENCH_H

#include "Item.h"
#include "../Robot.h"

class Wrench: public Item{
    public:
        Wrench();
        virtual std::string get_name() const override;
        virtual void use(Robot& user) override;
};

#endif