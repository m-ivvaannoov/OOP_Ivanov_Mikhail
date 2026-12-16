#ifndef SHIELD_H
#define SHIELD_H

#include "Status.h"

#include <algorithm>

class Shield: public Status{
    private:
        int shield_points;
    public:
        Shield(int shield_durability);
        virtual std::string get_name() const override;
        virtual int damage_processing(int damage) override;
        virtual bool is_complete() const override;
        virtual bool merge_status(Status& other_status) override;
        virtual int get_save_value() const override;
};

#endif