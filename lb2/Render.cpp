#include "Render.h"

void Render::render_game(GameState& game_state){
    Field& field = game_state.get_field();
    int height = field.get_height();
    int width = field.get_width();
    std::vector<std::vector<char>> output_field(height, std::vector<char>(width, '\0'));

    for (int y = 0; y < height; y++){
        for (int x = 0; x < width; x++){
            Cell& cell = field.get_cell(x, y);
            CellType cell_type = cell.get_cell_type();
            Factory* factory = game_state.get_factory({x, y});
            if (!cell.is_visible()){
                output_field[y][x] = '?';
            }
            else if (factory != nullptr){
                if (factory->is_not_broken()){
                    output_field[y][x] = 'F';
                }
                else{
                    output_field[y][x] = 'f';
                }
            }
            else if (cell_type == CellType::Empty){
                output_field[y][x] = 'x';
            }
            else if (cell_type == CellType::Blocked){
                output_field[y][x] = '#';
            }
            else if (cell_type == CellType::Slowing_2_steps){
                output_field[y][x] = '~';
            }
            else if (cell_type == CellType::Slowing_3_steps){ 
                output_field[y][x] = '*';
            }
        }
    }
    
    auto& robots = game_state.get_robots();
    auto& robot_positions = game_state.get_robot_positions();
    for (int i = 0; i < robots.size(); i++){
        std::pair<int, int> position = robot_positions[i];
        if (field.is_valid_pos(position)){
            if (robots[i].is_player()){
                output_field[position.second][position.first] = 'P';
            }
            else if (!field.get_cell(position).is_visible()){
                output_field[position.second][position.first] = '?';
            }
            else{
                output_field[position.second][position.first] = 'E';
            }
        }
    }

    for (int y = 0; y < height; y++){
        for (int x = 0; x < width; x++){
            std::cout << output_field[y][x];
            if (x == width - 1){
                std::cout << '\n';
            }
            else{
                std::cout << ' ';
            }
        }
    }
    this->display_player_stats(game_state);
}

void Render::display_player_stats(GameState& game_state){
    Robot &player = game_state.get_player();
    std::cout << "HP: " << player.get_hp() << '/' << player.get_max_hp() << '\n';
    std::cout << "Energy: " << player.get_energy() << '/' << player.get_max_energy() << '\n';
    std::cout << "EXP: " << player.get_exp() << '/' << player.get_exp_to_rank() << '\n';
    std::cout << "Rank: " << player.get_rank() << '\n';
}