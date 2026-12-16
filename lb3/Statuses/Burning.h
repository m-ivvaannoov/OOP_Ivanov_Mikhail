#ifndef BURNING_H
#define BURNING_H

#include "Status.h"

#include <algorithm>

class Burning: public Status{
    private:
        int turns_left;
        int damage;
    public:
        Burning(int duration = 2);
        virtual std::string get_name() const override;
        virtual int turn_start_damage() override;
        virtual bool is_complete() const override;
        virtual bool merge_status(Status& other_status) override;
        virtual int get_save_value() const override;
};

#endif