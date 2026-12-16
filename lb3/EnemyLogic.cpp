#include "EnemyLogic.h"

Direction EnemyLogic::choose_direction(GameState& game_state, std::pair<int, int> this_enemy_pos) const{
    std::vector<std::pair<int, int>> targets = {};
    auto& robot_positions = game_state.get_robot_positions();
    for (int i = 0; i < robot_positions.size(); i++){
        if (robot_positions[i] == this_enemy_pos){
            continue;
        }
        if (robot_positions[i] == game_state.get_player_position()){
            targets.push_back(robot_positions[i]);
        }
        else if (game_state.get_robots()[i].get_hp() <= 25 && game_state.get_distance(robot_positions[i], this_enemy_pos) <= 3){
            targets.insert(targets.begin(), robot_positions[i]);
        } //т.е. если поблизости есть хворающий друже, то он пойдет к нему. если нет - будет нападать
    }
    if (targets.size() > 0){
        return this->get_direction(targets[0], this_enemy_pos);
    }
    else{
        return Direction::Down;
    }
}

Direction EnemyLogic::get_direction(std::pair<int, int> target_pos, std::pair<int, int> this_enemy_pos) const{
    int dist_x = target_pos.first - this_enemy_pos.first;
    int dist_y = target_pos.second - this_enemy_pos.second;
    if (std::abs(dist_x) > std::abs(dist_y)){
        if (dist_x < 0){
            return Direction::Left;
        }
        else{
            return Direction::Right;
        }
    }
    else{
        if (dist_y < 0){
            return Direction::Up;
        }
        else{
            return Direction::Down;
        }
    }
}