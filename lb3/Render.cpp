#include "Render.h"

template <class Visual>
std::string Render<Visual>::color_code(ConsoleColor color) const{
    return "\033[" + std::to_string(int(color)) + "m";
}

template <class Visual>
void Render<Visual>::print_symbol(DisplayEntity entity) const{
    RenderStyle style = this->visual.get_style(entity);
    std::cout << this->color_code(style.color) << style.symbol << "\033[0m";
}

template <class Visual>
DisplayEntity Render<Visual>::apply_highlight(DisplayEntity entity, const Cell& cell) const{
    if (!cell.is_visible()){
        return entity;
    }
    switch (this->mode){
        case Mode::Normal:
            break;
        case Mode::Enemy_Highlight:
            if (!cell.is_free() && entity == DisplayEntity::Enemy){
                return DisplayEntity::EnemyHighlight;
            }
            break;
        case Mode::Blocked_Highlight:
            if (entity == DisplayEntity::Blocked){
                return DisplayEntity::BlockedHighlight;
            }
            break;
        case Mode::Status_Highlight:
            if (cell.get_status_count() > 0 && entity != DisplayEntity::Player){
                return DisplayEntity::StatusHighlight;
            }
            break;
    }
    return entity;
}

template <class Visual>
void Render<Visual>::render_main_menu(bool custom_visual_selected, int difficulty_level) const{
    std::string difficulty_name = "";
    switch (difficulty_level){
        case 0:
            difficulty_name = "Easy";
            break;
        case 1:
            difficulty_name = "Normal";
            break;
        case 2:
            difficulty_name = "Hard";
            break;
    }
    std::cout << "Main menu:\n"
              << "1 - New game\n"
              << "2 - Load game\n"
              << "3 - Change difficulty [current: " << difficulty_name << "]\n"
              << "4 - Visual style [current: " << (custom_visual_selected ? "Custom" : "Standard") << "]\n"
              << "0 - Exit\n\n";
}

template <class Visual>
void Render<Visual>::render_new_game_menu() const{
    std::cout << "New game:\n"
              << "1 - Fixed levels\n"
              << "2 - Random levels (8)\n"
              << "3 - Infinite mode\n"
              << "0 - Back\n\n";
}

template <class Visual>
void Render<Visual>::render_load_game() const{
    this->render_message("Load slot (1-5, 0 - cancel):");
}

template <class Visual>
bool Render<Visual>::visual_is_valid() const{
    return this->visual.is_valid();
}

template <class Visual>
std::string Render<Visual>::visual_error() const{
    return this->visual.get_error();
}

template <class Visual>
void Render<Visual>::render_game(GameState& game_state) const{
    Field& field = game_state.get_field();
    const int height = field.get_height();
    const int width = field.get_width();
    std::vector<std::vector<DisplayEntity>> output_field(height, std::vector<DisplayEntity>(width, DisplayEntity::Unknown));

    for (int y = 0; y < height; y++){
        for (int x = 0; x < width; x++){
            Cell& cell = field.get_cell(x, y);
            Factory* factory = game_state.get_factory({x, y});

            if (!cell.is_visible()){
                output_field[y][x] = DisplayEntity::Unknown;
            }
            else if (factory != nullptr){
                output_field[y][x] = factory->is_not_broken() ? DisplayEntity::Factory : DisplayEntity::BrokenFactory;
            }
            else{
                switch (cell.get_cell_type()){
                    case CellType::Empty:
                        output_field[y][x] = DisplayEntity::Empty;
                        break;
                    case CellType::Blocked:
                        output_field[y][x] = DisplayEntity::Blocked;
                        break;
                    case CellType::Slowing_2_steps:
                        output_field[y][x] = DisplayEntity::Slowing2;
                        break;
                    case CellType::Slowing_3_steps:
                        output_field[y][x] = DisplayEntity::Slowing3;
                        break;
                }
            }
        }
    }

    const auto& robots = game_state.get_robots();
    const auto& robot_positions = game_state.get_robot_positions();
    for (int i = 0; i < robots.size() && i < robot_positions.size(); i++){
        const std::pair<int, int> position = robot_positions[i];
        if (!field.is_valid_pos(position)){
            continue;
        }
        if (robots[i].is_player()){
            output_field[position.second][position.first] = DisplayEntity::Player;
        }
        else if (field.get_cell(position).is_visible()){
            output_field[position.second][position.first] = DisplayEntity::Enemy;
        }
        else{
            output_field[position.second][position.first] = DisplayEntity::Unknown;
        }
    }

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            Cell& cell = field.get_cell(x, y);
            DisplayEntity entity = this->apply_highlight(output_field[y][x], cell);
            this->print_symbol(entity);
            
            if (x == width - 1){
                std::cout << '\n';
            }
            else{
                std::cout << ' ';
            }
        }
    }
    this->render_player_stats(game_state);
}

template <class Visual>
void Render<Visual>::render_player_stats(GameState& game_state) const{
    Robot& player = game_state.get_player();
    std::cout << "HP: " << player.get_hp() << '/' << player.get_max_hp() << '\n'
              << "Energy: " << player.get_energy() << '/' << player.get_max_energy() << '\n'
              << "EXP: " << player.get_exp() << '/' << player.get_exp_to_rank() << '\n'
              << "Rank: " << player.get_rank() << '\n';
}

template <class Visual>
void Render<Visual>::render_starting_ability_menu() const{
    std::cout << "Choose starting ability:\n"
              << "0 - Blow around\n"
              << "1 - Long strike\n"
              << "2 - Healing\n"
              << "3 - Teleportation\n\n";
}

template <class Visual>
void Render<Visual>::render_ability_menu(const std::vector<std::unique_ptr<Ability>>& abilities) const{
    std::cout << "Choose ability:\n";
    for (int i = 0; i < abilities.size(); i++){
        if (abilities[i]){
            std::cout << i << " - " << abilities[i]->get_name() << " (Cost: " << abilities[i]->get_energy_cost() << ")\n";
        }
    }
    std::cout << "9 - Cancel.\n";
}

template <class Visual>
void Render<Visual>::render_inventory(const std::vector<std::unique_ptr<Item>>& items) const{
    std::cout << "Inventory:\n";
    for (int i = 0; i < items.size(); i++){
        if (items[i]){
            std::cout << i << " - " << items[i]->get_name() << '\n';
        }
    }
    std::cout << "9 - Cancel.\n";
}

template <class Visual>
void Render<Visual>::render_level_up(Robot& player, const std::vector<std::unique_ptr<Ability>>& abilities, bool upgrades_disabled) const{
    std::cout << "Level up! Your rank now: " << player.get_rank() << ".\n"
              << "Choose ability to learn or upgrade:\n";

    const auto& learned_abilities = player.get_abilities();
    for (int i = 0; i < abilities.size(); i++){
        if (!abilities[i]){
            continue;
        }
        bool already_learned = false;
        for (const auto& learned: learned_abilities){
            if (learned && learned->get_name() == abilities[i]->get_name()){
                already_learned = true;
                break;
            }
        }
        if (upgrades_disabled && already_learned){
            continue;
        }
        std::cout << i << " - " << abilities[i]->get_name() << (already_learned ? " [Upgrade]\n" : " [Learn]\n");
    }
}

template <class Visual>
void Render<Visual>::render_steps_left(int steps_left, int total_steps) const{
    std::cout << "Steps left: " << steps_left << '/' << total_steps << "\n\n";
}

template <class Visual>
void Render<Visual>::render_coordinate_prompt(char coordinate) const{
    std::cout << "Enter " << coordinate << " coord: ";
}

template <class Visual>
void Render<Visual>::render_message(const std::string& message) const{
    std::cout << message << '\n';
}

template <class Visual>
void Render<Visual>::render_controls_status(bool used_default_controls) const{
    if (used_default_controls){
        this->render_message("settings.txt is invalid. Controls set to default.\n");
    }
    else{
        this->render_message("Controls taken from settings.txt.\n");
    }
}

template <class Visual>
void Render<Visual>::render_guide() const{
    std::cout << "Guide: ";
    this->print_symbol(DisplayEntity::Empty);
    std::cout << " - empty cell, ";
    this->print_symbol(DisplayEntity::Blocked);
    std::cout << " - blocked cell, ";
    this->print_symbol(DisplayEntity::Slowing2);
    std::cout << " - slowing cell (move - 2 steps), ";
    this->print_symbol(DisplayEntity::Slowing3);
    std::cout << " - slowing cell (move - 3 steps).\n";
    this->print_symbol(DisplayEntity::Player);
    std::cout << " - player robot, ";
    this->print_symbol(DisplayEntity::Enemy);
    std::cout << " - enemy robots, ";
    this->print_symbol(DisplayEntity::Factory);
    std::cout << " - factory, ";
    this->print_symbol(DisplayEntity::BrokenFactory);
    std::cout << " - broken factory.\n";
}

template <class Visual>
void Render<Visual>::render_item_found(const std::string& item_name) const{
    std::cout << "You found item - " << item_name << "!\n";
}

template <class Visual>
void Render<Visual>::render_ability_result(const std::string& ability_name, bool upgraded) const{
    std::cout << ability_name << (upgraded ? " upgraded!\n" : " learned!\n");
}

template <class Visual>
void Render<Visual>::render_game_over() const{
    this->render_message("You lose!\n");
}

template <class Visual>
void Render<Visual>::render_won() const{
    this->render_message("You won the game!\n");
}

template <class Visual>
void Render<Visual>::render_robot_damage(int damage, Robot& robot) const{
    std::string name = robot.is_player() ? "Player" : "Enemy";
    std::cout << name << " took " << damage << " damage!\n";
    std::cout << name << " HP: " << robot.get_hp() << '/' << robot.get_max_hp() << '\n';
    if (!robot.is_alive()){
        std::cout << name << " destroyed!\n";
    }
}

template <class Visual>
void Render<Visual>::render_robot_healing(int restored, Robot& robot) const{
    std::string name = robot.is_player() ? "Player" : "Robot";
    std::cout << name << " restored " << restored << " HP!\n";
    std::cout << name << " HP: " << robot.get_hp() << '/' << robot.get_max_hp() << '\n';
}

template <class Visual>
void Render<Visual>::render_energy_restored(int restored, Robot& robot) const{
    std::string name = robot.is_player() ? "Player" : "Robot";
    std::cout << name << " restored " << restored << " energy!\n";
    std::cout << "Energy: " << robot.get_energy() << '/' << robot.get_max_energy() << '\n';
}

template <class Visual>
void Render<Visual>::render_exp_gained(int amount) const{
    std::cout << "Experience gained: +" << amount << " EXP!\n";
}

template <class Visual>
void Render<Visual>::render_factory_damage(int damage, Factory& factory) const {
    std::cout << "Factory took " << damage << " damage!\n";
    std::cout << "Factory HP: " << factory.get_hp() << '/' << factory.get_max_hp() << '\n';
    if (!factory.is_not_broken()){
        std::cout << "Factory destroyed!\n";
    }
}

template <class Visual>
void Render<Visual>::mode_switch(){
    switch (this->mode){
        case Mode::Normal:
            this->mode = Mode::Enemy_Highlight;
            break;
        case Mode::Enemy_Highlight:
            this->mode = Mode::Blocked_Highlight;
            break;
        case Mode::Blocked_Highlight:
            this->mode = Mode::Status_Highlight;
            break;
        case Mode::Status_Highlight:
            this->mode = Mode::Normal;
            break;
    }
}

template class Render<StandardVisual>;
template class Render<CustomVisual>;