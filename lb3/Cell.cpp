#include "Cell.h"

Cell::Cell(CellType cell_type){
    this->cell_type = cell_type;
    this->fullness = false;
    this->visibility = false;
}

Cell::Cell():Cell(CellType::Empty){}

CellType Cell::get_cell_type() const{
    return this->cell_type;
}

void Cell::set_cell_type(CellType cell_type){
    if (this->is_free()){
        this->cell_type = cell_type;
    }
}

bool Cell::is_visible() const{
    return this->visibility;
}

void Cell::set_visibility(bool visibility){
    this->visibility = visibility;
}

bool Cell::is_passable() const{
    return (this->cell_type != CellType::Blocked);
}

bool Cell::is_free() const{
    return !this->fullness;
}

void Cell::set_fullness(bool fullness){
    if (this->is_passable()){
        this->fullness = fullness;
    }
}

int Cell::get_movement_cost() const{
    switch(cell_type){
        case (CellType::Empty):
            return 1;
        case (CellType::Blocked):
            return 9999;
        case (CellType::Slowing_2_steps):
            return 2;
        case (CellType::Slowing_3_steps):
            return 3;
    }
    return 0;

}

bool Cell::can_go_through() const{
    return (this->is_passable() && this->is_free());
}

void Cell::add_status(std::unique_ptr<Status> status){
    if (status && this->statuses.size() < 2){
        this->statuses.push_back(std::move(status));
    }
}

std::unique_ptr<Status> Cell::take_random_status(){
    if (!this->get_status_count()){
        return nullptr;
    }
    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> dis(0, this->get_status_count() - 1);

    int status_index = dis(gen);
    auto status = std::move(statuses[status_index]);
    this->statuses.erase(statuses.begin() + status_index);
    return status;
}

int Cell::get_status_count() const{
    return this->statuses.size();
}

std::vector<std::unique_ptr<Status>>& Cell::get_statuses(){
    return this->statuses;
}