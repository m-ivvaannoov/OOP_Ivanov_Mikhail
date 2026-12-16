#ifndef RENDER_H
#define RENDER_H

#include "GameState.h"
#include "RenderStyle.h"
#include "StandardVisual.h"
#include "CustomVisual.h"

#include <iostream>

enum class Mode{Normal, Enemy_Highlight, Blocked_Highlight, Status_Highlight};

template <class Visual = StandardVisual>
class Render{
    private:
        Mode mode = Mode::Normal;
        Visual visual;

        std::string color_code(ConsoleColor color) const;
        void print_symbol(DisplayEntity entity) const;
        DisplayEntity apply_highlight(DisplayEntity entity, const Cell& cell) const;
    public:
        void render_main_menu(bool is_custom_visual, int difficulty_level) const;
        void render_new_game_menu() const;
        void render_load_game() const;

        bool visual_is_valid() const;
        std::string visual_error() const;

        void render_game(GameState& game_state) const;
        void render_starting_ability_menu() const;
        void render_ability_menu(const std::vector<std::unique_ptr<Ability>>& abilities) const;
        void render_inventory(const std::vector<std::unique_ptr<Item>>& items) const;
        void render_level_up(Robot& player, const std::vector<std::unique_ptr<Ability>>& abilities, bool upgrades_disabled = false) const;
        void render_steps_left(int steps_left, int total_steps) const;
        void render_coordinate_prompt(char coordinate) const;
        void render_player_stats(GameState& game_state) const;

        void render_message(const std::string& message) const;
        void render_controls_status(bool used_default_controls) const;
        void render_guide() const;
        void render_item_found(const std::string& item_name) const;
        void render_ability_result(const std::string& ability_name, bool upgraded) const;
        void render_game_over() const;
        void render_won() const;

        void render_robot_damage(int damage, Robot& robot) const;
        void render_robot_healing(int restored, Robot& robot) const;
        void render_energy_restored(int restored, Robot& robot) const;
        void render_exp_gained(int amount) const;
        void render_factory_damage(int damage, Factory& factory) const;

        void mode_switch();
};

#endif