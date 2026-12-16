#include "Robot.h"

Robot::Robot(Robot_stats& stats){
    this->max_hp = std::max(stats.max_hp, 1);
    this->hp = this->max_hp;
    this->max_energy = std::max(stats.max_energy, 1);
    this->energy = this->max_energy;
    this->attack = std::max(stats.attack, 1);
    this->healing = std::max(stats.healing, 1);
    this->exp = 0;
    this->exp_to_rank_up = 200;
    this->rank = 1;
    this->speed = std::max(stats.speed, 1);
    this->vision = std::max(stats.vision, 1);
    this->playable = stats.playable;
    if (this->is_player()){
        this->inventory = std::make_unique<Inventory>();
    }
}

int Robot::get_hp() const{
    return this->hp;
}

int Robot::get_max_hp() const{
    return this->max_hp;
}

int Robot::get_attack() const{
    int boost = 0;
    for (auto& status: statuses){
        boost += status->attack_increase();
    }
    return this->attack + boost;
}

int Robot::get_energy() const{
    return this->energy;
}

int Robot::get_max_energy() const{
    return this->max_energy;
}

int Robot::get_exp() const{
    return this->exp;
}

int Robot::get_exp_to_rank() const{
    return this->exp_to_rank_up;
}

int Robot::get_rank() const{
    return this->rank;
}

int Robot::get_speed() const{
    return this->speed;
}

int Robot::get_vision() const{
    return this->vision;
}

std::vector<std::unique_ptr<Ability>>& Robot::get_abilities(){
    return this->abilities;
}

std::vector<std::unique_ptr<Status>>& Robot::get_statuses(){
    return this->statuses;
}

std::unique_ptr<Inventory>& Robot::get_inventory(){
    return this->inventory;
}

bool Robot::is_player() const{
    return this->playable;
}

bool Robot::is_alive() const{
    return (this->hp > 0);
}

void Robot::take_damage(int damage){
    for (auto& status: statuses){
        damage = status->damage_processing(damage);
    }
    this->remove_completed_statuses();
    this->hp = std::max(this->hp - damage, 0);
}

void Robot::heal(int healing){
    this->hp = std::min(this->hp + healing, this->max_hp);
}

void Robot::process_status_turn_start(){
    int damage = 0;
    for (auto& status: statuses){
        damage += status->turn_start_damage();
    }
    this->take_damage(damage);
    this->remove_completed_statuses();
}

void Robot::process_status_turn_end(){
    for (auto& status: statuses){
        status->turn_end();
    }
    this->remove_completed_statuses();
}

bool Robot::is_slowed_down(){
    for (auto& status: statuses){
        if (status->movement_restriction()){
            return true;
        }
    }
    return false;
}

bool Robot::is_overloaded(){
    for (auto& status: statuses){
        if (status->blocking_use_ability()){
            return true;
        }
    }
    this->remove_completed_statuses();
    return false;
}

void Robot::remove_completed_statuses(){
    for (int i = this->statuses.size() - 1; i >= 0; i--){
        if (statuses[i]->is_complete()){
            statuses.erase(statuses.begin() + i);
        }
    }
}

void Robot::rank_up(){
    this->max_hp += 20;
    this->attack += 10;
    this->max_energy += 4;
    this->exp_to_rank_up += 200;
    if (this->rank % 2 == 0){
        this->speed += 1;
    }
    if (this->rank % 3 == 0){
        this->vision += 1;
    }
    this->rank++;
}

void Robot::increase_exp(){
    this->exp += 100;
    while (this->exp >= this->exp_to_rank_up){
        this->exp -= this->exp_to_rank_up;
        rank_up();
    }
}

void Robot::interaction(Robot& another){
    if (this->is_player() != another.is_player()){
        another.take_damage(this->attack);
    }
    else{
        another.heal(this->healing);
    }
}

void Robot::spend_energy(int energy_cost){
    this->energy = std::max(0, this->energy - energy_cost);
}

void Robot::restore_energy(int energy){
    this->energy = std::min(this->energy + energy, this->max_energy);
}

void Robot::add_ability(std::unique_ptr<Ability> ability){
    this->abilities.push_back(std::move(ability));
}

void Robot::add_status(std::unique_ptr<Status> status){
    if (!status){
        return;
    }
    for (auto& stat: this->statuses){
        if (stat->merge_status(*status)){
            return;
        }
    }
    this->statuses.push_back(std::move(status));
}

void Robot::add_item(std::unique_ptr<Item> item){
    if (this->inventory){
        this->inventory->add_item(std::move(item));
    }
}

void Robot::apply_strength_multiplier(float multiplier){
    if (this->is_player()){
        return;
    }
    int old_max_hp = this->max_hp;
    this->max_hp = std::max(1, int(std::round(this->max_hp * multiplier)));
    this->hp = this->max_hp;
    this->attack = std::max(1, int(std::round(this->attack * multiplier)));
    this->healing = std::max(1, int(std::round(this->healing * multiplier)));
}

Robot::SavedState Robot::get_saved_state() const{
    return {this->hp, this->max_hp, this->attack, this->healing,
            this->energy, this->max_energy, this->exp, this->exp_to_rank_up,
            this->rank, this->speed, this->vision, this->playable};
}

Robot::Robot(SavedState& stats){
    this->hp = stats.hp;
    this->max_hp = stats.max_hp;
    this->attack = stats.attack;
    this->healing = stats.healing;
    this->energy = stats.energy;
    this->max_energy = stats.max_energy;
    this->exp = stats.exp;
    this->exp_to_rank_up = stats.exp_to_rank_up;
    this->rank = stats.rank;
    this->speed = stats.speed;
    this->vision = stats.vision;
    this->playable = stats.playable;
    if (this->is_player()){
        this->inventory = std::make_unique<Inventory>();
    }
}