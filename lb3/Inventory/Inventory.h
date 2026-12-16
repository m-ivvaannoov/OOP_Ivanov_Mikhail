#ifndef INVENTORY_H
#define INVENTORY_H

#include <vector>
#include <memory>

#include "Item.h"

class Robot;

class Inventory{
    private:
        std::vector<std::unique_ptr<Item>> items;
    public:
        void add_item(std::unique_ptr<Item> item);
        void use_item(int index, Robot& player);
        std::vector<std::unique_ptr<Item>>& get_items();
};

#endif