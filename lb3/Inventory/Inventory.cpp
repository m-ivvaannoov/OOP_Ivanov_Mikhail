#include "Inventory.h"

void Inventory::add_item(std::unique_ptr<Item> item){
    this->items.push_back(std::move(item));
}

void Inventory::use_item(int index, Robot& player){
    items[index]->use(player);
    items.erase(items.begin() + index);
}

std::vector<std::unique_ptr<Item>>& Inventory::get_items(){
    return this->items;
}
