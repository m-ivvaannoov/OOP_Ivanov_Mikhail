#ifndef GAME_H
#define GAME_H

#include "Controller.h"
#include "GameState.h"
#include "EnemyLogic.h"
#include "Movement.h"
#include "Render.h"

#include "Abilities/BlowAround.h"
#include "Abilities/LongStrike.h"
#include "Abilities/Healing.h"
#include "Abilities/Teleportation.h"

#include "Statuses/Slowdown.h"
#include "Statuses/Overload.h"
#include "Statuses/Burning.h"
#include "Statuses/Shield.h"

#include <random>

class Game{
    private:
        GameState game_state;
        Movement movement;
        Controller controller;
        EnemyLogic enemy_logic;
        Render render;

        void start_game();
        void update_visibility();
        bool player_turn();
        void enemy_spawn();
        void enemy_turn();

        std::unique_ptr<Status> create_random_status();
        void ability_use(Robot& robot);
        void level_up();
        int move_or_interaction(Robot& robot, Direction direction);
    public:
        void run();
        Game();
};

#endif