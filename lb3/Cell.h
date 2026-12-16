#ifndef CELL_H
#define CELL_H

#include <vector>
#include <memory>
#include <random>

#include "Statuses/Status.h"

enum class CellType {Empty, Blocked, Slowing_2_steps, Slowing_3_steps};

class Robot;

class Cell{
    private:
        CellType cell_type;
        bool fullness;
        bool visibility;
        std::vector<std::unique_ptr<Status>> statuses;
    public:
        Cell();
        Cell(CellType cell_type);
        
        CellType get_cell_type() const;
        void set_cell_type(CellType cell_type);
        bool is_visible() const;
        void set_visibility(bool visibility);
        bool is_passable() const;
        bool is_free() const;
        void set_fullness(bool fullness);
        int get_movement_cost() const;
        bool can_go_through() const;

        void add_status(std::unique_ptr<Status> status);
        std::unique_ptr<Status> take_random_status();
        int get_status_count() const;
        std::vector<std::unique_ptr<Status>>& get_statuses();
};

#endif