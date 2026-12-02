#ifndef ENEMY_LOGIC_H
#define ENEMY_LOGIC_H

#include "GameState.h"

#include <cstdlib>

class EnemyLogic{
    public:
        Direction choose_direction(GameState& game_state, std::pair<int, int> this_enemy_pos) const;
        Direction get_direction(std::pair<int, int> target_pos, std::pair<int, int> this_enemy_pos) const;
};

#endif