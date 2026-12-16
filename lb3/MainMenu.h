#ifndef MAIN_MENU_H
#define MAIN_MENU_H

#include "Game.h"
#include "Difficulty.h"

#include "Generators/FixedLevelGenerator.h"
#include "Generators/RandomLevelGenerator.h"
#include "Generators/InfiniteLevelGenerator.h"

class MainMenu{
    private:
        Controller controller;
        Render<StandardVisual> standard_render;
        Render<CustomVisual> custom_render;
        SaveLoadSystem save_load;
        bool custom_visual_selected = false;
        Difficulty difficulty;

        void show_main_menu();
        void new_game();
        void load_game();

        template <class LevelGenerator>
        void start_game();

        template <class LevelGenerator>
        void start_loaded_game(GameState&& loaded_state, SaveLoadSystem::SaveMetadata metadata);
    public:
        MainMenu(const std::string& settings = "settings.txt");
        void run();
};

#endif