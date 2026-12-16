#include "MainMenu.h"

#include <iostream>

MainMenu::MainMenu(const std::string& settings): controller(settings) {}

void MainMenu::show_main_menu(){
    if (this->custom_visual_selected){
        this->custom_render.render_main_menu(true, this->difficulty.get_difficulty_level());
    }
    else{
        this->standard_render.render_main_menu(false, this->difficulty.get_difficulty_level());
    }
}

void MainMenu::new_game(){
    while (true){
        this->standard_render.render_new_game_menu();
        switch (this->controller.get_number()){
            case 1:
                this->start_game<FixedLevelGenerator>();
                return;
            case 2:
                this->start_game<RandomLevelGenerator<8>>();
                return;
            case 3:
                this->start_game<InfiniteLevelGenerator>();
                return;
            case 0:
                return;
            default:
                this->standard_render.render_message("Invalid menu choice.\n");
                break;
        }
    }
}

void MainMenu::load_game(){
    this->standard_render.render_load_game();
    int slot = this->controller.get_number();
    if (slot == 0){
        return;
    }
    GameState loaded_state(Field(), {0, 0});
    SaveLoadSystem::SaveMetadata metadata;
    if (!this->save_load.load_game(slot, loaded_state, metadata)){
        this->standard_render.render_message("Could not load this save.\n");
        return;
    }

    if (metadata.generator_type == "Fixed"){
        this->start_loaded_game<FixedLevelGenerator>(std::move(loaded_state), metadata);
    }
    else if (metadata.generator_type == "Random"){
        this->start_loaded_game<RandomLevelGenerator<8>>(std::move(loaded_state), metadata);
    }
    else if (metadata.generator_type == "Infinite"){
        this->start_loaded_game<InfiniteLevelGenerator>(std::move(loaded_state), metadata);
    }
}

template <class LevelGenerator>
void MainMenu::start_game(){
    if (this->custom_visual_selected){
        Game<LevelGenerator, CustomVisual> game(this->controller, this->custom_render, this->save_load, this->difficulty);
        game.run();
    }
    else{
        Game<LevelGenerator, StandardVisual> game(this->controller, this->standard_render, this->save_load, this->difficulty);
        game.run();
    }
}

template <class LevelGenerator>
void MainMenu::start_loaded_game(GameState&& loaded_state, SaveLoadSystem::SaveMetadata metadata){
    std::string error_message = "The save does not match the selected game mode or level data.\n";
    if (this->custom_visual_selected){
        Game<LevelGenerator, CustomVisual> game(this->controller, this->custom_render, this->save_load, this->difficulty);
        if (!game.load_saved_game(std::move(loaded_state), metadata)){
            this->custom_render.render_message(error_message);
            return;
        }
        game.run();
    }
    else{
        Game<LevelGenerator, StandardVisual> game(this->controller, this->standard_render, this->save_load, this->difficulty);
        if (!game.load_saved_game(std::move(loaded_state), metadata)){
            this->standard_render.render_message(error_message);
        }   
        game.run();
    }
}

void MainMenu::run(){
    while (true){
        this->show_main_menu();
        switch (this->controller.get_number()){
            case 1:
                this->new_game();
                break;
            case 2:
                this->load_game();
                break;
            case 3:{
                int next_level = (this->difficulty.get_difficulty_level() + 1) % 3;
                this->difficulty.configure(DifficultyLevel(next_level));
                break;
            }
            case 4:
                this->custom_visual_selected = !this->custom_visual_selected;
                break;
            case 0:
                return;
            default:
                this->standard_render.render_message("Invalid menu choice.\n");
        }
    }
}