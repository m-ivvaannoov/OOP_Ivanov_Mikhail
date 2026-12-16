#ifndef INCREASEATTACK_H
#define INCREASEATTACK_H

#include "Status.h"

class IncreaseAttack: public Status{
    private:
        int boost;
        int turns_left;
    public:
        IncreaseAttack(int duration = 3);
        virtual std::string get_name() const override;
        virtual void turn_end() override;
        virtual int attack_increase() override;
        virtual bool is_complete() const override;
        virtual bool merge_status(Status& other_status) override;
        virtual int get_save_value() const override;
};

#endif