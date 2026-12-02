#ifndef RENDER_H
#define RENDER_H

#include "GameState.h"

#include <iostream>

class Render{
    public:
        void render_game(GameState& game_state);
        void display_player_stats(GameState& game_state);
};

#endif