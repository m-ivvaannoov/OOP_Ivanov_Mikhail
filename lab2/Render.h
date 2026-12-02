#ifndef RENDER_H
#define RENDER_H

#include "GameState.h"

#include <iostream>

enum class Mode{Normal, Enemy_Highlight, Blocked_Highlight, Status_Highlight};

class Render{
    private:
        Mode mode = Mode::Normal;
    public:
        void render_game(GameState& game_state);
        void display_player_stats(GameState& game_state);
        void mode_switch();
};

#endif