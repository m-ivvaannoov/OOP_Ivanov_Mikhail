#include "Field.h"

Field::Field(int width, int height){
    this->width = std::min(std::max(width, MIN_FIELD_SIZE), MAX_FIELD_SIZE);
    this->height = std::min(std::max(height, MIN_FIELD_SIZE), MAX_FIELD_SIZE);
    cells.resize(this->height);
    for (auto& row: cells){
        row.resize(this->width);
    }
}

Field::Field():Field(MIN_FIELD_SIZE, MIN_FIELD_SIZE){}

int Field::get_width() const{
    return this->width;
}

int Field::get_height() const{
    return this->height;
}

bool Field::is_valid_pos(int x, int y) const{
    return (0 <= x && this->width > x && 0 <= y && this->height > y);
}

bool Field::is_valid_pos(std::pair<int, int> position) const{
    return this->is_valid_pos(position.first, position.second);
}

bool Field::can_move_to(int x, int y) const{
    return (this->is_valid_pos(x, y) && this->cells[y][x].can_go_through());
}

bool Field::can_move_to(std::pair<int, int> position) const{
    return this->can_move_to(position.first, position.second);
}

Cell& Field::get_cell(int x, int y){
    if (this->is_valid_pos(x, y)){
        Cell& cell = this->cells[y][x];
        return cell;
    }
    throw std::out_of_range("");
}

Cell& Field::get_cell(std::pair<int, int> position){
    return this->get_cell(position.first, position.second);
}