#ifndef LEVEL_READER_H
#define LEVEL_READER_H

#include "../GameState.h"
#include "LevelBuilder.h"

#include <fstream>
#include <string>

class LevelBuilder;

class LevelReader{
    private:
        std::ifstream file;
        int levels_remaining;
        int line_number;
        std::string error;
    public:
        LevelReader();

        bool read_data_line(std::string& line);
        bool read_count(const std::string& expected_command, int& count);
        bool read_enemy(LevelBuilder& builder);
        bool read_factory(LevelBuilder& builder);
        void set_error(const std::string& message);

        bool open(const std::string& file_name);
        bool read_next_level(GameState& destination, Robot* previous_player = nullptr, bool preserve_player_statuses = false);

        int get_levels_remaining() const;
        const std::string& get_error() const;
    };

#endif
