#ifndef SAVE_LOAD_SYSTEM_H
#define SAVE_LOAD_SYSTEM_H

#include "GameState.h"

#include "Abilities/BlowAround.h"
#include "Abilities/Healing.h"
#include "Abilities/LongStrike.h"
#include "Abilities/Teleportation.h"

#include "Inventory/Batteries.h"
#include "Inventory/MachineGun.h"
#include "Inventory/Wrench.h"

#include "Statuses/Burning.h"
#include "Statuses/IncreaseAttack.h"
#include "Statuses/ItemObtaining.h"
#include "Statuses/Overload.h"
#include "Statuses/Shield.h"
#include "Statuses/Slowdown.h"

#include <algorithm>
#include <fstream>
#include <iosfwd>
#include <cstdio>

class SaveLoadSystem{
    private:
        int slot_count = 5;
        std::string get_slot_path(int slot);

        bool write_status(std::ostream& file, Status& status);
        bool read_status(std::istream& file, std::unique_ptr<Status>& status);
        std::unique_ptr<Status> create_status(std::string name, int value);

        bool write_ability(std::ostream& file, Ability& ability);
        bool read_ability(std::istream& file, std::unique_ptr<Ability>& ability);
        std::unique_ptr<Ability> create_ability(std::string name, int value);

        bool write_item(std::ostream& file, Item& item);
        bool read_item(std::istream& file, std::unique_ptr<Item>& item);
        std::unique_ptr<Item> create_item(std::string name);

        bool write_robot(std::ostream& file, Robot& robot, std::pair<int, int> position);
        bool read_robot(std::istream& file, Robot& robot, std::pair<int, int>& position);
    public:
        struct SaveMetadata{
            std::string generator_type;
            int generator_progress = 0;
            bool player_turn_in_progress = false;
            int steps_left = 0;
            int difficulty_level = 0;
            std::vector<int> modifiers;
            bool ability_used_this_turn = false;
        };

        bool save_game(int slot, GameState& game_state, SaveMetadata& metadata);
        bool load_game(int slot, GameState& game_state, SaveMetadata& metadata);
        bool slot_exists(int slot);
};

#endif