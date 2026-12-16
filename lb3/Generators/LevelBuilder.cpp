#include "LevelBuilder.h"

LevelBuilder::LevelBuilder(GameState& final_state): final_state(final_state), previous_player(nullptr), player_added(false), preserve_player_statuses(false), engine(std::random_device{}()) {}

bool LevelBuilder::begin_level(int width, int height, Robot* previous_player, bool preserve_player_statuses){
    this->error.clear();
    this->working_state.reset();
    this->previous_player = previous_player;
    this->player_added = false;
    this->preserve_player_statuses = preserve_player_statuses;

    if (width < MIN_FIELD_SIZE || height < MIN_FIELD_SIZE || width > MAX_FIELD_SIZE || height > MAX_FIELD_SIZE){
        this->error = "The field dimensions are outside the specified range.";
        return false;
    }
    this->working_state = std::make_unique<GameState>(Field(width, height), std::pair<int, int>{0, 0});
    return true;
}

int LevelBuilder::get_width() const{
    return this->working_state ? this->working_state->get_field().get_width() : 0;
}

int LevelBuilder::get_height() const{
    return this->working_state ? this->working_state->get_field().get_height() : 0;
}

const std::string& LevelBuilder::get_error() const{
    return this->error;
}

bool LevelBuilder::set_row(int y, const std::string& row){
    if (y < 0 || y >= this->get_height() || row.size() != this->get_width()){
        this->error = "Map row has an invalid coordinate or width";
        return false;
    }
    for (int x = 0; x < this->get_width(); x++) {
        if (!this->set_cell(x, y, row[x])) return false;
    }
    return true;
}

bool LevelBuilder::set_cell(int x, int y, char symbol){
    Cell& cell = this->working_state->get_field().get_cell(x, y);
    switch (symbol){
        case '.': 
            cell.set_cell_type(CellType::Empty);
            break;
        case '#':
            cell.set_cell_type(CellType::Blocked);
            break;
        case '~':
            cell.set_cell_type(CellType::Slowing_2_steps);
            break;
        case '*':
            cell.set_cell_type(CellType::Slowing_3_steps);
            break;
        default:
            this->error = "Unknown map symbol";
            return false;
    }
    return true;
}

bool LevelBuilder::set_slowing_cell(int x, int y, char symbol){
    Cell& cell = this->working_state->get_field().get_cell(x, y);
    if (!cell.is_free() || cell.get_cell_type() != CellType::Empty){
        return false;
    }
    return this->set_cell(x, y, symbol);
}

bool LevelBuilder::is_free_position(int x, int y) const{
    Field& field = this->working_state->get_field();
    if (!field.is_valid_pos(x, y)){
        return false;
    }
    Cell& cell = this->working_state->get_field().get_cell(x, y);
    bool not_entity = this->working_state->get_robot({x, y}) == nullptr && this->working_state->get_factory({x, y}) == nullptr;
    return cell.can_go_through() && not_entity;
}

bool LevelBuilder::set_player_position(int x, int y){
    if (this->player_added || !this->is_free_position(x, y)){
        this->error = "Player spawn position is invalid or occupied";
        return false;
    }
    Robot::Robot_stats player_stats{100, 20, 20, 50, 2, 2, true};
    this->working_state->add_robot(Robot(player_stats), {x, y});
    this->player_added = true;
    return true;
}

Robot LevelBuilder::create_enemy(EnemyTier tier){
    Robot::Robot_stats stats{};
    switch (tier){
        case EnemyTier::TierLow:
            stats = {40, 10, 10, 50, 2, 1, false};
            break;
        case EnemyTier::TierMid:
            stats = {70, 12, 15, 50, 2, 2, false};
            break;
        case EnemyTier::TierHigh:
            stats = {100, 15, 20, 50, 3, 3, false};
            break;
    }

    Robot enemy(stats);
    std::uniform_int_distribution<int> ability_distribution(0, 1);
    if (ability_distribution(this->engine) == 0){
        enemy.add_ability(std::make_unique<Healing>());
    }
    else{
        enemy.add_ability(std::make_unique<Teleportation>());
    }
    return enemy;
}

bool LevelBuilder::add_enemy(EnemyTier tier, int x, int y){
    if (!this->is_free_position(x, y)){
        return false;
    }
    this->working_state->add_robot(this->create_enemy(tier), {x, y});
    return true;
}

bool LevelBuilder::add_factory(int x, int y){
    for (int dy = 0; dy < 2; dy++){
        for (int dx = 0; dx < 2; dx++){
            if (!this->is_free_position(x + dx, y + dy)){
                return false;
            }
        }
    }
    this->working_state->add_factory(Factory(5, 60), {x, y});
    return true;
}

std::unique_ptr<Status> LevelBuilder::create_random_status(){
    std::uniform_int_distribution<int> distribution(0, 4);
    switch (distribution(this->engine)){
        case 0: return std::make_unique<Slowdown>(1);
        case 1: return std::make_unique<Overload>();
        case 2: return std::make_unique<Burning>(3);
        case 3: return std::make_unique<Shield>(15);
        case 4: return std::make_unique<ItemObtaining>();
    }
    return nullptr;
}

void LevelBuilder::add_random_cell_statuses(){
    Field& field = this->working_state->get_field();
    std::uniform_int_distribution<int> chance(1, 100);

    for (int y = 0; y < field.get_height(); y++) {
        for (int x = 0; x < field.get_width(); x++) {
            Cell& cell = field.get_cell(x, y);
            if (cell.can_go_through()){
                int rand = chance(this->engine);
                if (rand <= 10){
                    cell.add_status(this->create_random_status());
                    cell.add_status(this->create_random_status());
                }
                else if (rand <= 30){
                    cell.add_status(this->create_random_status());
                }
            }
        }
    }
}

bool LevelBuilder::finish_level(){
    if (!this->working_state || !this->player_added){
        this->error = "Cannot finish level: field or player is missing";
        return false;
    }

    if (this->previous_player != nullptr){
        if (!this->previous_player->is_player()) {
            this->error = "The carried robot is not the player";
            return false;
        }
        Robot player = std::move(*this->previous_player);
        if (!this->preserve_player_statuses){
            player.get_statuses().clear();
        }
        player.restore_energy(player.get_max_energy());
        this->working_state->replace_player(std::move(player));
    }

    this->add_random_cell_statuses();
    this->final_state = std::move(*this->working_state);
    this->working_state.reset();
    this->previous_player = nullptr;
    return true;
}