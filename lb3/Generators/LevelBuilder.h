#ifndef LEVEL_BUILDER_H
#define LEVEL_BUILDER_H

#include <string>
#include <random>
#include <utility>

#include "../GameState.h"

#include "../Abilities/Healing.h"
#include "../Abilities/Teleportation.h"

#include "../Statuses/Slowdown.h"
#include "../Statuses/Overload.h"
#include "../Statuses/Burning.h"
#include "../Statuses/Shield.h"
#include "../Statuses/IncreaseAttack.h"
#include "../Statuses/ItemObtaining.h"

enum class EnemyTier{
	TierLow,
	TierMid,
	TierHigh
};

class LevelBuilder{
    private:
        GameState& final_state;
        std::unique_ptr<GameState> working_state;
        Robot* previous_player;
        bool player_added;
        bool preserve_player_statuses;
        std::mt19937 engine;
        std::string error;
    public:
        LevelBuilder(GameState& final_state);

        bool begin_level(int width, int height, Robot* previous_player = nullptr, bool preserve_player_statuses = false);
        bool set_row(int y, const std::string& row);
        bool set_cell(int x, int y, char symbol);
        bool set_slowing_cell(int x, int y, char symbol);
        bool set_player_position(int x, int y);
        bool add_enemy(EnemyTier tier, int x, int y);
        bool add_factory(int x, int y);
        bool finish_level();

        bool is_free_position(int x, int y) const;
        Robot create_enemy(EnemyTier tier);
        std::unique_ptr<Status> create_random_status();
        void add_random_cell_statuses();

        int get_width() const;
        int get_height() const;
        const std::string& get_error() const;
};

#endif