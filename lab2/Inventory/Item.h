#ifndef ITEM_H
#define ITEM_H

#include <string>

class Robot;

class Item{
    public:
        virtual ~Item() = default;
        virtual std::string get_name() const = 0;
        virtual void use(Robot& user) = 0;
};

#endif