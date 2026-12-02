#include "Movement.h"

std::pair<int, int> Movement::get_neighbor_coord(std::pair<int, int> position, Direction direction) const{
    int x = position.first;
    int y = position.second;
    switch (direction){
        case (Direction::Up):
            return {x, y - 1};
        case (Direction::Down):
            return {x, y + 1};
        case (Direction::Left):
            return {x - 1, y};
        case (Direction::Right):
            return {x + 1, y};
    }
    return position;
}

bool Movement::move(std::pair<int, int> position, Direction direction, Field& field){
    std::pair<int, int> neighbor = this->get_neighbor_coord(position, direction);
    return field.can_move_to(neighbor);
}

void Movement::remove_from_field(std::pair<int, int> position, Field& field){
    field.get_cell(position).set_fullness(false);
}