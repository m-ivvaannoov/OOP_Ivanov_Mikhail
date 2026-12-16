#include "SaveLoadSystem.h"

std::string SaveLoadSystem::get_slot_path(int slot){
    return "Saves/slot_" + std::to_string(slot) + ".txt";
}

bool SaveLoadSystem::slot_exists(int slot){
    if (slot < 1 || slot > slot_count) return false;
    std::ifstream file(get_slot_path(slot));
    return file.is_open();
}

bool SaveLoadSystem::write_status(std::ostream& file, Status& status){
    file << "STATUS " << status.get_name() << ' ' << status.get_save_value() << '\n';
    return bool(file);
}

std::unique_ptr<Status> SaveLoadSystem::create_status(std::string name, int value){
    if (name == "Burning") return std::make_unique<Burning>(value);
    if (name == "IncreaseAttack") return std::make_unique<IncreaseAttack>(value);
    if (name == "ItemObtaining") return std::make_unique<ItemObtaining>();
    if (name == "Overload"){
        auto status = std::make_unique<Overload>();
        if (value == 0) status->blocking_use_ability();
        return status;
    }
    if (name == "Shield") return std::make_unique<Shield>(value);
    if (name == "Slowdown") return std::make_unique<Slowdown>(value);
    return nullptr;
}

bool SaveLoadSystem::read_status(std::istream& file, std::unique_ptr<Status>& status){
    std::string marker;
    std::string name;
    int value = 0;
    if (!(file >> marker >> name >> value)) return false;
    status = create_status(name, value);
    return status != nullptr;
}

bool SaveLoadSystem::write_ability(std::ostream& file, Ability& ability){
    file << "ABILITY " << ability.get_name() << ' ' << ability.get_save_value() << '\n';
    return bool(file);
}

std::unique_ptr<Ability> SaveLoadSystem::create_ability(std::string name, int value){
    std::unique_ptr<Ability> ability;

    if (name == "BlowAround") ability = std::make_unique<BlowAround>();
    else if (name == "Healing") ability = std::make_unique<Healing>();
    else if (name == "LongStrike") ability = std::make_unique<LongStrike>();
    else if (name == "Teleportation") ability = std::make_unique<Teleportation>();
    else return nullptr;

    for (int attempts = 0; ability->get_save_value() != value && attempts < 1000; attempts++){
        int previous_value = ability->get_save_value();
        ability->upgrade();
        if (ability->get_save_value() == previous_value) return nullptr;
    }
    return (ability->get_save_value() == value ? std::move(ability) : nullptr);
}

bool SaveLoadSystem::read_ability(std::istream& file, std::unique_ptr<Ability>& ability){
    std::string marker;
    std::string name;
    int value = 0;
    if (!(file >> marker >> name >> value)) return false;
    ability = create_ability(name, value);
    return ability != nullptr;
}

bool SaveLoadSystem::write_item(std::ostream& file, Item& item){
    file << "ITEM " << item.get_name() << '\n';
    return bool(file);
}

std::unique_ptr<Item> SaveLoadSystem::create_item(std::string name){
    if (name == "Batteries") return std::make_unique<Batteries>();
    if (name == "MachineGun") return std::make_unique<MachineGun>();
    if (name == "Wrench") return std::make_unique<Wrench>();
    return nullptr;
}

bool SaveLoadSystem::read_item(std::istream& file, std::unique_ptr<Item>& item){
    std::string marker;
    std::string name;
    if (!(file >> marker >> name)) return false;
    item = create_item(name);
    return item != nullptr;
}

bool SaveLoadSystem::write_robot(std::ostream& file, Robot& robot, std::pair<int, int> position){
    Robot::SavedState state = robot.get_saved_state();

    file << "ROBOT " << position.first << ' ' << position.second << ' '
         << state.hp << ' ' << state.max_hp << ' ' << state.attack << ' ' << state.healing << ' '
         << state.energy << ' ' << state.max_energy << ' ' << state.exp << ' ' << state.exp_to_rank_up << ' '
         << state.rank << ' ' << state.speed << ' ' << state.vision << ' ' << state.playable << '\n';

    std::vector<std::unique_ptr<Ability>>& abilities = robot.get_abilities();
    file << "ABILITIES " << abilities.size() << '\n';
    for (auto& ability: abilities){
        if (!ability || !write_ability(file, *ability)) return false;
    }

    std::vector<std::unique_ptr<Status>>& statuses = robot.get_statuses();
    file << "STATUSES " << statuses.size() << '\n';
    for (auto& status: statuses){
        if (!status || !write_status(file, *status)) return false;
    }

    std::unique_ptr<Inventory>& inventory = robot.get_inventory();
    int item_count = inventory ? int(inventory->get_items().size()) : 0;
    file << "ITEMS " << item_count << '\n';
    if (inventory){
        for (auto& item: inventory->get_items()){
            if (!item || !write_item(file, *item)) return false;
        }
    }
    file << "END_ROBOT\n";
    return bool(file);
}

bool SaveLoadSystem::read_robot(std::istream& file, Robot& robot, std::pair<int, int>& position){
    std::string marker;
    int playable = 0;
    Robot::SavedState state;

    if (!(file >> marker >> position.first >> position.second >> state.hp >> state.max_hp
          >> state.attack >> state.healing >> state.energy >> state.max_energy
          >> state.exp >> state.exp_to_rank_up >> state.rank >> state.speed
          >> state.vision >> playable)){
        return false;
    }
    state.playable = (playable != 0);

    Robot loaded_robot(state);
    int count = 0;
    if (!(file >> marker >> count)) return false;

    for (int i = 0; i < count; i++){
        std::unique_ptr<Ability> ability;
        if (!read_ability(file, ability)) return false;
        loaded_robot.get_abilities().push_back(std::move(ability));
    }

    if (!(file >> marker >> count)) return false;
    for (int i = 0; i < count; i++){
        std::unique_ptr<Status> status;
        if (!read_status(file, status)) return false;
        loaded_robot.get_statuses().push_back(std::move(status));
    }

    if (!(file >> marker >> count)) return false;
    for (int i = 0; i < count; i++){
        std::unique_ptr<Item> item;
        if (!read_item(file, item)) return false;
        loaded_robot.add_item(std::move(item));
    }
    if (!(file >> marker)) return false;
    robot = std::move(loaded_robot);
    return true;
}

bool SaveLoadSystem::save_game(int slot, GameState& game_state, SaveMetadata& metadata){
    if (slot < 1 || slot > slot_count) return false;

    std::string path = get_slot_path(slot);
    std::string temporary_path = path + "_tmp.txt";
    std::string backup_path = path + "_backup.txt";
    std::ofstream file(temporary_path, std::ios::trunc);
    if (!file.is_open()) return false;

    Field& field = game_state.get_field();
    int width = field.get_width();
    int height = field.get_height();

    file << "SAVE_FILE\n";
    file << "GENERATOR " << metadata.generator_type << ' ' << metadata.generator_progress << '\n';
    file << "DIFFICULTY " << metadata.difficulty_level << ' ' << metadata.modifiers.size();
    for (int modifier: metadata.modifiers){
        file << ' ' << modifier;
    }
    file << '\n';
    file << "TURN " << metadata.player_turn_in_progress << ' ' << metadata.steps_left << '\n' << metadata.ability_used_this_turn << '\n';
    file << "FIELD " << width << ' ' << height << '\n';
    std::pair<int, int> player_spawn = game_state.get_player_spawn();
    file << "PLAYER_SPAWN " << player_spawn.first << ' ' << player_spawn.second << '\n';
    file << "CELLS " << width * height << '\n';

    for (int y = 0; y < height; y++){
        for (int x = 0; x < width; x++){
            Cell& cell = field.get_cell(x, y);
            auto& statuses = cell.get_statuses();
            file << "CELL " << int(cell.get_cell_type()) << ' ' << cell.is_visible() << ' ' << statuses.size() << '\n';

            for (auto& status: statuses){
                if (!status || !write_status(file, *status)){
                    file.close();
                    std::remove(temporary_path.c_str());
                    return false;
                }
            }
        }
    }

    std::vector<Robot>& robots = game_state.get_robots();
    std::vector<std::pair<int, int>>& robot_positions = game_state.get_robot_positions();
    file << "ROBOTS " << robots.size() << '\n';
    for (std::size_t i = 0; i < robots.size(); i++){
        if (!write_robot(file, robots[i], robot_positions[i])){
            file.close();
            std::remove(temporary_path.c_str());
            return false;
        }
    }

    std::vector<Factory>& factories = game_state.get_factories();
    std::vector<std::pair<int, int>>& factory_positions = game_state.get_factory_positions();
    file << "FACTORIES " << factories.size() << '\n';
    for (std::size_t i = 0; i < factories.size(); i++){
        Factory::SavedState state = factories[i].get_saved_state();
        std::pair<int, int> position = factory_positions[i];
        file << "FACTORY " << position.first << ' ' << position.second << ' '
             << state.spawn_interval << ' ' << state.spawn_countdown << ' '
             << state.hp << ' ' << state.max_hp << '\n';
    }
    file << "END_SAVE\n";
    file.flush();

    if (!file){
        file.close();
        std::remove(temporary_path.c_str());
        return false;
    }
    file.close();

    std::remove(backup_path.c_str());
    bool had_previous_save = slot_exists(slot);

    if (had_previous_save && std::rename(path.c_str(), backup_path.c_str()) != 0){
        std::remove(temporary_path.c_str());
        return false;
    }
    if (std::rename(temporary_path.c_str(), path.c_str()) != 0){
        if (had_previous_save) std::rename(backup_path.c_str(), path.c_str());
        std::remove(temporary_path.c_str());
        return false;
    }
    if (had_previous_save) std::remove(backup_path.c_str());
    return true;
}

bool SaveLoadSystem::load_game(int slot, GameState& game_state, SaveMetadata& metadata){
    if (slot < 1 || slot > slot_count) return false;

    std::ifstream file(get_slot_path(slot));
    if (!file.is_open()) return false;
    std::string marker;
    if (!(file >> marker)) return false;

    SaveMetadata loaded_metadata;
    if (!(file >> marker >> loaded_metadata.generator_type >> loaded_metadata.generator_progress)) return false;
    
    int modifier_count = 0;
    if (!(file >> marker >> loaded_metadata.difficulty_level >> modifier_count)) return false;
    for (int i = 0; i < modifier_count; i++){
        int modifier = -1;
        if (!(file >> modifier)) return false;
        if (std::find(loaded_metadata.modifiers.begin(), loaded_metadata.modifiers.end(), modifier) != loaded_metadata.modifiers.end()){
            return false;
        }
        loaded_metadata.modifiers.push_back(modifier);
    }
    int expected_modifiers = loaded_metadata.difficulty_level;
    if (modifier_count != expected_modifiers) return false;

    int turn_in_progress = 0;
    int ability_used = 0;
    if (!(file >> marker >> turn_in_progress >> loaded_metadata.steps_left >> ability_used)) return false;
    loaded_metadata.ability_used_this_turn = ability_used != 0;
    loaded_metadata.player_turn_in_progress = (turn_in_progress != 0);

    int width = 0;
    int height = 0;
    if (!(file >> marker >> width >> height)) return false;

    std::pair<int, int> player_spawn;
    if (!(file >> marker >> player_spawn.first >> player_spawn.second)) return false;
    int cell_count = 0;
    if (!(file >> marker >> cell_count)) return false;
    if (cell_count != width * height) return false;

    GameState loaded_state(Field(width, height), player_spawn);
    Field& loaded_field = loaded_state.get_field();
    for (int y = 0; y < height; y++){
        for (int x = 0; x < width; x++){
            Cell& cell = loaded_field.get_cell(x, y);
            int cell_type = 0;
            int visibility = 0;
            int status_count = 0;

            if (!(file >> marker >> cell_type >> visibility >> status_count)) return false;
            cell.set_cell_type(CellType(cell_type));
            cell.set_visibility(visibility != 0);

            for (int i = 0; i < status_count; i++){
                std::unique_ptr<Status> status;
                if (!read_status(file, status)) return false;
                cell.add_status(std::move(status));
            }
        }
    }

    std::vector<std::vector<bool>> occupied(height, std::vector<bool>(width, false));
    int robot_count = 0;
    if (!(file >> marker >> robot_count)) return false;

    for (int i = 0; i < robot_count; i++){
        Robot::Robot_stats default_stats{1, 1, 1, 1, 1, 1, false};
        Robot robot(default_stats);
        std::pair<int, int> position;
        if (!read_robot(file, robot, position)) return false;

        occupied[position.second][position.first] = true;
        loaded_state.add_robot(std::move(robot), position);
    }

    int factory_count = 0;
    if (!(file >> marker >> factory_count)) return false;

    for (int i = 0; i < factory_count; i++){
        Factory::SavedState state;
        int x = 0;
        int y = 0;
        if (!(file >> marker >> x >> y >> state.spawn_interval >> state.spawn_countdown >> state.hp >> state.max_hp)){
            return false;
        }

        for (int dy = 0; dy < 2; dy++){
            for (int dx = 0; dx < 2; dx++){
                int cell_x = x + dx;
                int cell_y = y + dy;
                occupied[cell_y][cell_x] = true;
            }
        }
        loaded_state.add_factory(Factory(state), {x, y});
    }

    if (!(file >> marker)) return false;
    file >> std::ws;
    if (!file.eof()) return false;
    game_state = std::move(loaded_state);
    metadata = std::move(loaded_metadata);
    return true;
}