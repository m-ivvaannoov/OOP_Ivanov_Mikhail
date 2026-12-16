#ifndef SLOWDOWN_H
#define SLOWDOWN_H

#include "Status.h"

#include <algorithm>

class Slowdown: public Status{
    private:
        int turns_left;
    public:
        Slowdown(int duration = 1);
        virtual std::string get_name() const override;
        virtual void turn_end() override;
        virtual bool movement_restriction() override;
        virtual bool is_complete() const override;
        virtual bool merge_status(Status& other_status) override;
        virtual int get_save_value() const override;
};

#endif