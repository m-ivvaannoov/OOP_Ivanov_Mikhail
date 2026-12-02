#ifndef MOVEMENT_H
#define MOVEMENT_H

#include "Field.h"

enum class Direction {Up, Down, Left, Right};

class Movement{
    public:
        std::pair<int, int> get_neighbor_coord(std::pair<int, int> position, Direction direction) const;
        bool move(std::pair<int, int> position, Direction direction, Field& field);
        void remove_from_field(std::pair<int, int> position, Field& field);
};

#endif