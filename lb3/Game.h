#ifndef GAME_H
#define GAME_H

#include "Controller.h"
#include "GameState.h"
#include "EnemyLogic.h"
#include "Movement.h"
#include "Render.h"
#include "SaveLoadSystem.h"
#include "Difficulty.h"

#include "Abilities/BlowAround.h"
#include "Abilities/LongStrike.h"
#include "Abilities/Healing.h"
#include "Abilities/Teleportation.h"

#include "Statuses/Slowdown.h"
#include "Statuses/Overload.h"
#include "Statuses/Burning.h"
#include "Statuses/Shield.h"
#include "Statuses/IncreaseAttack.h"
#include "Statuses/ItemObtaining.h"

#include "Inventory/Wrench.h"
#include "Inventory/Batteries.h"
#include "Inventory/MachineGun.h"

#include "Generators/FixedLevelGenerator.h"
#include "Generators/RandomLevelGenerator.h"
#include "Generators/InfiniteLevelGenerator.h"

#include <random>

template <class LevelGenerator, class Visual>
class Game{
    private:
        GameState game_state;
        Movement movement;
        Controller& controller;
        EnemyLogic enemy_logic;
        Render<Visual>& render;
        SaveLoadSystem& save_load;
        Difficulty difficulty;
        LevelGenerator level_generator;
        std::mt19937 engine;

        bool start_game();
        void update_visibility();
        bool player_turn();
        void enemy_spawn();
        void enemy_turn();
        void apply_enemy_difficulty();

        std::unique_ptr<Item> create_random_item();
        bool ability_use(Robot& robot);
        void item_use(Robot& robot);
        void level_up();
        int move_or_interaction(Robot& robot, Direction direction);

        int current_level = 0;
        bool game_was_loaded = false;
        bool resume_player_turn = false;
        int resume_steps_left = 0;
        bool loaded_during_player_turn = false;
        bool ability_used_this_turn = false;

        std::string get_generator_type();
        bool save_current_game(int steps_left);
        bool load_current_game();
    public:
        bool load_saved_game(GameState&& loaded_state, SaveLoadSystem::SaveMetadata metadata);
        void run();
        Game(Controller& controller, Render<Visual>& render, SaveLoadSystem& save_load, Difficulty& difficulty);
};

#endif