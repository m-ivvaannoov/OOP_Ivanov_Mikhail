#ifndef ITEMOBTAINING_H
#define ITEMOBTAINING_H

#include "Status.h"

class ItemObtaining: public Status{
    public:
        ItemObtaining();
        virtual std::string get_name() const override;
        virtual bool take_something() override;
        virtual bool is_complete() const override;
        virtual bool merge_status(Status& other_status) override;
        virtual int get_save_value() const override;
};

#endif