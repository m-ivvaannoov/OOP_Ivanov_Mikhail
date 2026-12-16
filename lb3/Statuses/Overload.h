#ifndef OVERLOAD_H
#define OVERLOAD_H

#include "Status.h"

class Overload: public Status{
    private:
        bool active;
    public:
        Overload();
        virtual std::string get_name() const override;
        virtual bool blocking_use_ability() override;
        virtual bool is_complete() const override;
        virtual bool merge_status(Status& other_status) override;
        virtual int get_save_value() const override;
};

#endif