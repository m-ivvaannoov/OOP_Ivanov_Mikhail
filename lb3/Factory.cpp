#include "Factory.h"

Factory::Factory(int spawn_interval, int max_hp){
    this->spawn_interval = spawn_interval;
    this->spawn_countdown = 0;
    this->max_hp = std::max(max_hp, 1);
    this->hp = this->max_hp;
}

int Factory::get_hp() const{
    return this->hp;
}

int Factory::get_max_hp() const{
    return this->max_hp;
}

bool Factory::is_not_broken() const{
    return this->hp > 0;
}

void Factory::take_damage(int damage){
    this->hp = std::max(this->hp - damage, 0);
}

bool Factory::spawn_time(){
    if (this->is_not_broken()){
        spawn_countdown++;
        if (spawn_countdown == spawn_interval){
            spawn_countdown = 0;
            return true;
        }
    }
    return false;
}

Factory::SavedState Factory::get_saved_state(){
    return {this->spawn_interval, this->spawn_countdown, this->hp, this->max_hp};
}

Factory::Factory(SavedState& stats){
    this->spawn_interval = stats.spawn_interval;
    this->spawn_countdown = stats.spawn_countdown;
    this->hp = stats.hp;
    this->max_hp = stats.max_hp;
}