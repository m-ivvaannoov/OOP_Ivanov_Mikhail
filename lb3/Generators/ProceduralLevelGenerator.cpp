#include "ProceduralLevelGenerator.h"

ProceduralLevelGenerator::ProceduralLevelGenerator(): engine(std::random_device{}()) {}

const std::string& ProceduralLevelGenerator::get_error() const{
    return this->error;
}

int ProceduralLevelGenerator::random_int(int minimum, int maximum){
    std::uniform_int_distribution<int> distribution(minimum, maximum);
    return distribution(this->engine);
}

bool ProceduralLevelGenerator::place_factory(LevelBuilder& builder, int width, int height){
    for (int attempt = 0; attempt < width * height * 10; attempt++){
        int x = this->random_int(3, width - 3);
        int y = this->random_int(1, height - 3);
        if (builder.add_factory(x, y)){
            return true;
        }
    }
    return false;
}

bool ProceduralLevelGenerator::place_enemy(LevelBuilder& builder, EnemyTier tier, int width, int height){
    for (int attempt = 0; attempt < width * height * 10; attempt++){
        int x = this->random_int(1, width - 2);
        int y = this->random_int(1, height - 2);
        if (std::abs(x) + std::abs(y) < 5){
            continue; // Враги должны быть поодаль от стартовой точки игрока
        }
        if (builder.add_enemy(tier, x, y)){
            return true;
        }
    }
    return false;
}

bool ProceduralLevelGenerator::generate(GameState& final_state, int level_number, Robot* previous_player, bool preserve_player_statuses){
    this->error.clear();
    level_number = std::max(level_number, 1);
    int size_step = std::min(level_number - 1, 7); //сложность повышается до 8 уровня
    int requested_size = 10 + 2 * size_step;

    LevelBuilder builder(final_state);
    if (!builder.begin_level(requested_size, requested_size, previous_player, preserve_player_statuses)){
        this->error = builder.get_error();
        return false;
    }
    int width = builder.get_width();
    int height = builder.get_height();

    if (!builder.set_player_position(0, 0)){
        this->error = builder.get_error();
        return false;
    }

    int barrier_count = std::min(1 + level_number / 2, width / 4); //вертикальные стены
    for (int barrier = 0; barrier < barrier_count; barrier++){
        int wall_x = this->random_int(3, width - 3);
        int gap_y = this->random_int(1, height - 2);
        for (int y = 1; y < height - 1; y++){
            if (std::abs(y - gap_y) <= 1){
                continue;
            }
            if (!builder.set_cell(wall_x, y, '#')){
                this->error = "Could not place procedural wall";
                return false;
            }
        }
    }

    int slow_cells = (width * height * std::min(1 + level_number, 8)) / 200; //замедляющие клетки
    for (int i = 0; i < slow_cells * 4; i++){
        int x = this->random_int(2, width - 3);
        int y = this->random_int(2, height - 3);
        char symbol = (this->random_int(0, 1) == 0) ? '~' : '*';
        builder.set_slowing_cell(x, y, symbol);
    }

    int factories_to_place = std::min(2 + level_number / 3, 3); //фабрики
    for (int i = 0; i < factories_to_place; i++){
        if (!this->place_factory(builder, width, height)){
            this->error = "Could not place all procedural factories";
            return false;
        }
    }

    int enemies_to_place = std::min(2 + level_number, (width * height) / 20); //враги
    EnemyTier tier = EnemyTier::TierLow;
    if (level_number >= 3 && level_number <= 5) tier = EnemyTier::TierMid;
    else if (level_number >= 6) tier = EnemyTier::TierHigh;
    for (int i = 0; i < enemies_to_place; i++){
        if (!this->place_enemy(builder, tier, width, height)){
            this->error = "Could not place all procedural enemies";
            return false;
        }
    }

    if (!builder.finish_level()){
        this->error = builder.get_error();
        return false;
    }
    return true;
}