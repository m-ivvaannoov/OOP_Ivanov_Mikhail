#include "GameState.h"

GameState::GameState(Field(field), std::pair<int, int>(player_spawn)): field(std::move(field)), player_spawn(player_spawn) {}

Field& GameState::get_field(){
    return this->field;
}

std::vector<Robot>& GameState::get_robots(){
    return this->robots;
}

std::vector<std::pair<int, int>>& GameState::get_robot_positions(){
    return this->robot_positions;
}

Robot& GameState::get_player(){
    return this->robots[0];
}

std::pair<int, int> GameState::get_player_position(){
    return this->robot_positions[0];
}

std::pair<int, int> GameState::get_player_spawn(){
    return player_spawn;
}

Robot* GameState::get_robot(std::pair<int, int> position){
    for (int i = 0; i < robot_positions.size(); i++) {
        if (robot_positions[i] == position){
            return &robots[i];
        }
    }
    return nullptr;
}

std::pair<int, int> GameState::get_robot_pos(Robot* robot){
    for (int i = 0; i < robots.size(); i++){
        if (&robots[i] == robot){
            return robot_positions[i];
        }
    }
    return {-1, -1};
}

Factory* GameState::get_factory(std::pair<int, int> position){
    for (int i = 0; i < factory_positions.size(); i++) {
        auto upper_left = factory_positions[i];
        if (position.first >= upper_left.first && position.first <= upper_left.first + 1){
            if (position.second >= upper_left.second && position.second <= upper_left.second + 1){
                return &factories[i];
            }
        }
    }
    return nullptr;
}

std::vector<Factory>& GameState::get_factories(){
    return this->factories;
}

std::vector<std::pair<int, int>>& GameState::get_factory_positions(){
    return this->factory_positions;
}

int GameState::get_distance(std::pair<int, int> pos1, std::pair<int, int> pos2) const{
    return (std::abs(pos1.first - pos2.first) + std::abs(pos1.second - pos2.second));
}

void GameState::add_robot(Robot robot, std::pair<int, int> position){
    this->field.get_cell(position).set_fullness(true);
    this->robots.push_back(std::move(robot));
    this->robot_positions.push_back(position);
}

void GameState::replace_player(Robot&& player){
    if (!this->robots.empty()){
        robots[0] = std::move(player);
    }
}

void GameState::add_factory(Factory factory, std::pair<int, int> upper_left){
    this->factories.push_back(factory);
    this->factory_positions.push_back(upper_left);
    
    for (int dy = 0; dy < 2; dy++){
        for (int dx = 0; dx < 2; dx++){
            this->field.get_cell({upper_left.first + dx, upper_left.second + dy}).set_fullness(true);
        }
    }
}

bool GameState::in_factory(std::pair<int, int> position) const{
    for (auto factory: this->factory_positions){
        if (position.first >= factory.first && position.first <= factory.first + 1){
            if (position.second >= factory.second && position.second <= factory.second + 1){
                return true;
            }
        }
    }
    return false;
}

void GameState::move_robot(Robot* robot, std::pair<int, int> new_pos) {
    for (size_t i = 0; i < robots.size(); ++i) {
        if (&robots[i] == robot) {
            this->field.get_cell(robot_positions[i]).set_fullness(false);
            this->field.get_cell(new_pos).set_fullness(true);
            robot_positions[i] = new_pos;
            return;
        }
    }
}

void GameState::remove_dead(Movement& movement){
    for (int i = this->robots.size() - 1; i > 0; i--){
        if (!this->robots[i].is_alive()){
            movement.remove_from_field(this->robot_positions[i], this->field);
            this->robots.erase(robots.begin() + i);
            this->robot_positions.erase(robot_positions.begin() + i);
        }
    }
}

bool GameState::win() const{
    return (this->robots[0].is_alive() && this->robots.size() == 1 && !this->robots.empty());
}

bool GameState::game_over() const{
    return (!this->robots[0].is_alive() || this->robots.empty());
}