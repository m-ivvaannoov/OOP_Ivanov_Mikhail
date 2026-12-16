#ifndef FIELD_H
#define FIELD_H

#include "Cell.h"

#include <vector>
#include <utility>
#include <stdexcept>
#include <algorithm>

const int MIN_FIELD_SIZE = 10;
const int MAX_FIELD_SIZE = 30;

class Field{
    private:
        std::vector<std::vector<Cell>> cells;
        int width;
        int height;
    public:
        Field();
        Field(int width, int height);

        int get_width() const;
        int get_height() const;
        bool is_valid_pos(int x, int y) const;
        bool is_valid_pos(std::pair<int, int> position) const;
        bool can_move_to(int x, int y) const;
        bool can_move_to(std::pair<int, int> position) const;
        Cell& get_cell(int x, int y);
        Cell& get_cell(std::pair<int, int> position);
};

#endif