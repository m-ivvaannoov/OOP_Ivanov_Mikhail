#ifndef ROBOT_H
#define ROBOT_H

#include "Abilities/Ability.h"
#include "Statuses/Status.h"
#include "Inventory/Inventory.h"
#include "Inventory/Item.h"

#include <vector>
#include <algorithm>
#include <utility>
#include <memory>
#include <cmath>

class Robot{
    private:
        int hp;
        int max_hp;
        int attack;
        int healing;
        int energy;
        int max_energy;
        int exp;
        int exp_to_rank_up;
        int rank;
        int speed;
        int vision;
        bool playable;
        std::vector<std::unique_ptr<Ability>> abilities;
        std::vector<std::unique_ptr<Status>> statuses;
        std::unique_ptr<Inventory> inventory;
    public:
        struct Robot_stats{
            int max_hp;
            int attack;
            int healing;
            int max_energy;
            int speed;
            int vision;
            bool playable;
        };
        
        struct SavedState{
            int hp;
            int max_hp;
            int attack;
            int healing;
            int energy;
            int max_energy;
            int exp;
            int exp_to_rank_up;
            int rank;
            int speed;
            int vision;
            bool playable;
        };

        Robot(Robot_stats& stats);
        explicit Robot(SavedState& stats);
        SavedState get_saved_state() const;

        int get_hp() const;
        int get_max_hp() const;
        int get_attack() const;
        int get_energy() const;
        int get_max_energy() const;
        int get_exp() const;
        int get_exp_to_rank() const;
        int get_rank() const;
        int get_speed() const;
        int get_vision() const;
        std::vector<std::unique_ptr<Ability>>& get_abilities();
        std::vector<std::unique_ptr<Status>>& get_statuses();
        std::unique_ptr<Inventory>& get_inventory();

        bool is_player() const;
        bool is_alive() const;

        void rank_up();
        void interaction(Robot& another);
        void take_damage(int damage);
        void heal(int healing);
        void apply_strength_multiplier(float multiplier);

        void process_status_turn_start();
        void process_status_turn_end();
        bool is_slowed_down();
        bool is_overloaded();
        void remove_completed_statuses();

        void increase_exp();
        void spend_energy(int energy_cost);
        void restore_energy(int energy);
        void add_ability(std::unique_ptr<Ability> ability);
        void add_status(std::unique_ptr<Status> status);
        void add_item(std::unique_ptr<Item> item);
};

#endif