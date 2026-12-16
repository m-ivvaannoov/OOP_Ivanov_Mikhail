#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "Field.h"
#include "Robot.h"
#include "Factory.h"
#include "Movement.h"

class GameState{
    private:
        Field field;
        std::vector<Robot> robots;
        std::vector<std::pair<int, int>> robot_positions;
        std::pair<int, int> player_spawn;
        //игрок - всегда первый в robots (robots[0])
        std::vector<Factory> factories;
        std::vector<std::pair<int, int>> factory_positions;
    public:
        GameState(Field field, std::pair<int, int> player_spawn);

        Field& get_field();
        std::vector<Robot>& get_robots();
        std::vector<std::pair<int, int>>& get_robot_positions();
        Robot* get_robot(std::pair<int, int> position);
        std::pair<int, int> get_robot_pos(Robot* robot);

        Robot& get_player();
        std::pair<int, int> get_player_position();
        std::pair<int, int> get_player_spawn();

        std::vector<Factory>& get_factories();
        Factory* get_factory(std::pair<int, int> position);
        std::vector<std::pair<int, int>>& get_factory_positions();
        bool in_factory(std::pair<int, int> position) const;

        void move_robot(Robot* robot, std::pair<int, int> new_pos);
        int get_distance(std::pair<int, int> pos1, std::pair<int, int> pos2) const;
        
        void add_robot(Robot robot, std::pair<int, int> pos);
        void add_factory(Factory factory, std::pair<int, int> upper_left);
        void replace_player(Robot&& player);
        void remove_dead(Movement& movement);
        bool win() const;
        bool game_over() const;
};

#endif