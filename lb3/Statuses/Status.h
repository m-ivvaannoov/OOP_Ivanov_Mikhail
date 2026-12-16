#ifndef STATUS_H
#define STATUS_H

#include <string>

class Status{
    public:
        virtual ~Status() = default;
        virtual std::string get_name() const = 0;

        virtual int turn_start_damage() {return 0;};
        virtual void turn_end() {};
        virtual bool movement_restriction() {return false;};
        virtual bool blocking_use_ability() {return false;};
        virtual int damage_processing(int damage) {return damage;};
        virtual int attack_increase() {return 0;};
        virtual bool take_something() {return false;};

        virtual bool is_complete() const = 0;
        virtual bool merge_status(Status& other_status) = 0;
        virtual int get_save_value() const = 0;
};

#endif