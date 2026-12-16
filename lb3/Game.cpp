#include "Game.h"

template <class LevelGenerator, class Visual>
Game<LevelGenerator, Visual>::Game(Controller& controller, Render<Visual>& render, SaveLoadSystem& save_load, Difficulty& difficulty):
    game_state(Field(), {0, 0}), level_generator(),
    controller(controller), render(render), difficulty(difficulty),
    save_load(save_load), engine(std::random_device{}()) {}

template <class LevelGenerator, class Visual>
bool Game<LevelGenerator, Visual>::start_game(){
    if (!this->level_generator.generate_next(this->game_state)){
        this->render.render_message("Could not generate the first level.\n");
        if (!this->level_generator.get_error().empty()){
            this->render.render_message(this->level_generator.get_error());
        }
        return false;
    }
    this->apply_enemy_difficulty();
    this->render.render_message(this->difficulty.get_description());
    this->update_visibility();
    this->render.render_starting_ability_menu();
    int choice = this->controller.get_number();
    if (choice < 0 || choice > 3){
        this->render.render_message("Invalid choice. The ability is chosen randomly.\n");
        std::uniform_int_distribution<int> dis(0, 3);
        choice = dis(this->engine);
    }

    Robot& player = this->game_state.get_player();
    switch (choice){
        case 0:
            player.add_ability(std::make_unique<BlowAround>());
            break;
        case 1:
            player.add_ability(std::make_unique<LongStrike>());
            break;
        case 2:
            player.add_ability(std::make_unique<Healing>());
            break;
        case 3:
            player.add_ability(std::make_unique<Teleportation>());
            break;
    }
    return true;
}

template <class LevelGenerator, class Visual>
void Game<LevelGenerator, Visual>::update_visibility(){
    Robot& player = this->game_state.get_player();
    std::pair<int, int> position = this->game_state.get_player_position();
    int vision = player.get_vision();
    Field& field = this->game_state.get_field();

    for (int y = position.second - vision; y <= position.second + vision; y++){
        for (int x = position.first - vision; x <= position.first + vision; x++){
            if (!field.is_valid_pos(x, y)){
                continue;
            }
            Cell& cell = field.get_cell(x, y);
            if (game_state.get_distance({x, y}, position) <= vision){
                cell.set_visibility(true);
            }
        }
    }
}

template <class LevelGenerator, class Visual>
bool Game<LevelGenerator, Visual>::player_turn(){
    auto& player = this->game_state.get_player();
    if (!this->resume_player_turn){
        this->ability_used_this_turn = false;
        if (this->difficulty.has_modifier(DifficultyModifier::RandomStatusEachTurn)){
            std::unique_ptr<Status> status = this->difficulty.create_random_status();
            if (status){
                std::string status_name = status->get_name();
                player.add_status(std::move(status));
                this->render.render_message("Random status applied: " + status_name + "\n");
            }
        }
        int hp_before = player.get_hp();
        player.process_status_turn_start();
        int damage = hp_before - player.get_hp();
        if (damage > 0){
            this->render.render_robot_damage(damage, player);
        }
        if (!player.is_alive()){
            return true;
        }
    }
    int speed = this->game_state.get_player().get_speed();
    int steps_left = speed;
    if (this->resume_player_turn){
        steps_left = this->resume_steps_left;
        this->resume_player_turn = false;
    }
    while (steps_left > 0){
        this->render.render_game(game_state);
        this->render.render_steps_left(steps_left, speed);
        Command command = this->controller.get_command();
        CommandType action = command.get_type();
        int movement_cost = 0;
        int begin_rank = player.get_rank();
        
        switch(action){
            case CommandType::MoveUp:{
                movement_cost = this->move_or_interaction(player, Direction::Up);
                break;
            }
            case CommandType::MoveDown:{
                movement_cost = this->move_or_interaction(player, Direction::Down);
                break;
            }
            case CommandType::MoveLeft:{
                movement_cost = this->move_or_interaction(player, Direction::Left);
                break;
            }
            case CommandType::MoveRight:{
                movement_cost = this->move_or_interaction(player, Direction::Right);
                break;
            }
            case CommandType::Ability:{
                if (this->difficulty.has_modifier(DifficultyModifier::OneAbilityPerTurn) && this->ability_used_this_turn){
                    this->render.render_message("Only one ability can be used per turn.\n");
                }
                else{
                    if (this->ability_use(player)){
                        this->ability_used_this_turn = true;
                        this->update_visibility();
                    }
                }
                break;
            }
            case CommandType::Inventory:{
                this->item_use(player);
                break;
            }
            case CommandType::ChangeMode:{
                this->render.mode_switch();
                break;
            }
            case CommandType::Skip:{
                player.process_status_turn_end();
                return true;
            }
            case CommandType::Save:{
                this->save_current_game(steps_left);
                break;
            }
            case CommandType::Load:{
                if (this->load_current_game()){
                    return true;
                }
                break;
            }
            case CommandType::Exit:{
                return false;
            }
            case CommandType::Invalid:{
                this->render.render_message("Unknown command.\n");
                break;
            }
        }
        while (begin_rank < player.get_rank()){
            this->level_up();
            begin_rank++;
        }
        if (movement_cost == -1){
            player.process_status_turn_end();
            return true;
        }
        else if (movement_cost == 9999){
            this->render.render_message("Cell is blocked\n");
        }
        else{
            steps_left -= movement_cost;
        }
    }
    player.process_status_turn_end();
    return true;
}

template <class LevelGenerator, class Visual>
std::unique_ptr<Item> Game<LevelGenerator, Visual>::create_random_item(){
    std::uniform_int_distribution<> dis(0, 2);
    switch(dis(this->engine)){
        case 0:
            return std::make_unique<Wrench>();
        case 1:
            return std::make_unique<Batteries>();
        case 2:
            return std::make_unique<MachineGun>();
    }
    return nullptr;
}

template <class LevelGenerator, class Visual>
bool Game<LevelGenerator, Visual>::ability_use(Robot& robot){
    if (robot.is_overloaded()){
        this->render.render_message("Robot is overloaded!\n");
        robot.spend_energy(20);
        return false;
    }
    auto& abilities = robot.get_abilities();
    this->render.render_ability_menu(abilities);
    auto& robots = this->game_state.get_robots();
    std::vector<int> hp_before;
    for (auto& target: robots){
        hp_before.push_back(target.get_hp());
    }
    int user_hp_before = robot.get_hp();

    int choice = this->controller.get_number();
    if (choice >= 0 && choice < abilities.size()){
        auto ability = abilities[choice].get();
        std::pair<int, int> target_pos = {-1, -1};
        if (ability->has_target()){
            this->render.render_coordinate_prompt('X');
            target_pos.first = this->controller.get_number();
            this->render.render_coordinate_prompt('Y');
            target_pos.second = this->controller.get_number();
        }

        bool can_use = false;
        if (ability->has_game_state() && ability->has_target()){
            can_use = ability->can_use(robot, this->game_state, target_pos);
            if (can_use){
                ability->use_ability(robot, this->game_state, target_pos);
            }
        }
        else if (ability->has_game_state()){
            can_use = ability->can_use(robot, this->game_state);
            if (can_use){
                ability->use_ability(robot, this->game_state);
            }
        }
        else{
            can_use = ability->can_use(robot);
            if (can_use){
                ability->use_ability(robot);
            }
        }
        if (can_use){
            for (int i = 0; i < robots.size(); i++){
                if (&robots[i] == &robot){
                    continue;
                }
                int damage = hp_before[i] - robots[i].get_hp();
                if (damage > 0){
                    this->render.render_robot_damage(damage, robots[i]); //вывод урона
                }

                if (robot.is_player() && !robots[i].is_player() && !robots[i].is_alive()){
                    robot.increase_exp();
                    this->render.render_exp_gained(100); //плюс опыт
                }
            }

            int restored = robot.get_hp() - user_hp_before;
            if (restored > 0){
                this->render.render_robot_healing(restored, robot); //вывод лечения
            }
        }
        else{
            this->render.render_message("You cannot use this ability.\n");
        }
        return can_use;
    }
    return false;
}

template <class LevelGenerator, class Visual>
void Game<LevelGenerator, Visual>::item_use(Robot& robot){
    auto& inventory = robot.get_inventory();
    if (!inventory){
        return;
    }
    auto& items = inventory->get_items();
    if (items.empty()){
        this->render.render_message("Inventory is empty!\n");
        return;        
    }
    this->render.render_inventory(items);
    int choice = this->controller.get_number();
    if (choice >= 0 && choice < items.size()){
        int hp_before = robot.get_hp();
        int energy_before = robot.get_energy();
        inventory->use_item(choice, robot);

        int hp_restored = robot.get_hp() - hp_before;
        int energy_restored = robot.get_energy() - energy_before;
        if (hp_restored > 0){
            this->render.render_robot_healing(hp_restored, robot);
        }
        if (energy_restored > 0){
            this->render.render_energy_restored(energy_restored, robot);
        }
    }
}

template <class LevelGenerator, class Visual>
void Game<LevelGenerator, Visual>::level_up(){
    Robot& player = this->game_state.get_player();
    auto& abilities = player.get_abilities();
    std::vector<std::unique_ptr<Ability>> all_abilities;
    all_abilities.push_back(std::make_unique<BlowAround>());
    all_abilities.push_back(std::make_unique<LongStrike>());
    all_abilities.push_back(std::make_unique<Healing>());
    all_abilities.push_back(std::make_unique<Teleportation>());

    const bool upgrades_disabled = this->difficulty.has_modifier(DifficultyModifier::DisableAbilityUpgrades);
    if (upgrades_disabled){
        bool has_new_ability = false;
        for (const auto& candidate: all_abilities){
            bool already_learned = false;
            for (const auto& learned: abilities){
                if (learned && learned->get_name() == candidate->get_name()){
                    already_learned = true;
                    break;
                }
            }
            if (!already_learned){
                has_new_ability = true;
                break;
            }
        }
        if (!has_new_ability){
            this->render.render_message("No new abilities are available; ability upgrades are disabled.\n");
            return;
        }
    }

    this->render.render_level_up(player, all_abilities, upgrades_disabled);
    int choice = this->controller.get_number();
    while (true){
        bool is_already_learned = false;
        if (choice >= 0 && choice < all_abilities.size()){
            for (const auto& learned: abilities){
                if (learned && learned->get_name() == all_abilities[choice]->get_name()){
                    is_already_learned = true;
                    break;
                }
            }
            if (!upgrades_disabled || !is_already_learned){
                break;
            }
        }
        this->render.render_message("Invalid choice. Please, choose an available ability.\n");
        choice = this->controller.get_number();
    }
    std::string ability_name = all_abilities[choice]->get_name();
    bool upgraded = false;
    if (!upgrades_disabled){
        for (auto& abils: abilities){
            if (abils->get_name() == ability_name){
                abils->upgrade();
                upgraded = true;
                break;
            }
        }
    }
    if (!upgraded){
        player.add_ability(std::move(all_abilities[choice]));
    }
    this->render.render_ability_result(ability_name, upgraded);
}

template <class LevelGenerator, class Visual>
void Game<LevelGenerator, Visual>::apply_enemy_difficulty(){
    for (auto& robot: this->game_state.get_robots()){
        if (!robot.is_player()){
            robot.apply_strength_multiplier(this->difficulty.get_enemy_multiplier());
        }
    }
}

template <class LevelGenerator, class Visual>
void Game<LevelGenerator, Visual>::enemy_spawn(){
    std::uniform_int_distribution<> dis(0, 1); 
    
    auto& robots = this->game_state.get_robots();
    auto& factories = this->game_state.get_factories();
    auto& factory_positions = this->game_state.get_factory_positions();
    for (int i = 0; i < factories.size(); i++){
        if (factories[i].spawn_time()){
            std::pair<int, int> factory_cell = factory_positions[i];
            bool spawned = false;

            for (int y = factory_cell.second - 1; y <= factory_cell.second + 2 && !spawned; y++){
                for (int x = factory_cell.first - 1; x <= factory_cell.first + 2 && !spawned; x++){
                    std::pair<int, int> position = {x, y};

                    if (!this->game_state.in_factory(position) && this->game_state.get_field().can_move_to(position)){
                        Robot::Robot_stats enemy_stats{50, 10, 10, 50, 1, 1, false};
                        this->game_state.add_robot(Robot(enemy_stats), position);
                        Robot& enemy = robots[robots.size() - 1];
                        enemy.apply_strength_multiplier(this->difficulty.get_enemy_multiplier() * 0.75);
                        switch(dis(this->engine)){
                            case 0:
                                enemy.add_ability(std::make_unique<Healing>());
                                break;
                            case 1:
                                enemy.add_ability(std::make_unique<Teleportation>());
                                break;
                        }
                        spawned = true;
                    }
                }
            }
        }
    }
}

template <class LevelGenerator, class Visual>
void Game<LevelGenerator, Visual>::enemy_turn(){
    for (auto& robot: this->game_state.get_robots()){
        if (!robot.is_player() && robot.is_alive()){
            int hp_before = robot.get_hp();
            robot.process_status_turn_start();
            int damage = hp_before - robot.get_hp();
            if (damage > 0){
                this->render.render_robot_damage(damage, robot);
            }
            if (!robot.is_alive()){
                continue;
            }
            int steps_left = robot.get_speed();

            while (steps_left > 0){
                Direction direction = this->enemy_logic.choose_direction(game_state, this->game_state.get_robot_pos(&robot));
                int movement_cost = this->move_or_interaction(robot, direction);
                if (movement_cost <= 0){
                    break;
                }
                steps_left -= movement_cost;
            }
            robot.process_status_turn_end();
        }
    }
}

template <class LevelGenerator, class Visual>
int Game<LevelGenerator, Visual>::move_or_interaction(Robot& robot, Direction direction){
    auto robot_position = this->game_state.get_robot_pos(&robot);
    std::pair<int, int> neighbor_coord = this->movement.get_neighbor_coord(robot_position, direction);
    Robot* interacting_robot = this->game_state.get_robot(neighbor_coord);
    Factory* interacting_factory = this->game_state.get_factory(neighbor_coord);

    if (interacting_robot){
        int hp_before = interacting_robot->get_hp();
        robot.interaction(*interacting_robot);
        int hp_after = interacting_robot->get_hp();
        if (hp_after < hp_before){
            int damage = hp_before - hp_after;
            this->render.render_robot_damage(damage, *interacting_robot);
        }
        else if (hp_after > hp_before){
            int restored = hp_after - hp_before;
            this->render.render_robot_healing(restored, *interacting_robot);
        }

        if (robot.is_player() && !interacting_robot->is_player() && !interacting_robot->is_alive()){
            robot.increase_exp();
            this->render.render_exp_gained(100);
        }
        return -1; //на взаимодействии ход заканчивается
    }

    else if (interacting_factory && robot.is_player()){
        int hp_before = interacting_factory->get_hp();
        interacting_factory->take_damage(robot.get_attack());
        int damage = hp_before - interacting_factory->get_hp();
        this->render.render_factory_damage(damage, *interacting_factory);
        return -1;
}

    if (this->movement.move(robot_position, direction, this->game_state.get_field())){
        if (robot.is_slowed_down()){
            this->render.render_message("You cannot move!\n");
            return 0;
        }
        Cell& cell = this->game_state.get_field().get_cell(neighbor_coord);
        auto status = cell.take_random_status();
        if (status && status->take_something()){
            if (robot.is_player()){
                auto item = this->create_random_item();
                auto item_name = item->get_name();
                robot.add_item(std::move(item));
                this->render.render_item_found(item_name);
            }
        }
        else if (status){
            robot.add_status(std::move(status));
        }
        this->game_state.move_robot(&robot, neighbor_coord); 
        if (robot.is_player()){
            this->update_visibility();
        }
        return this->game_state.get_field().get_cell(neighbor_coord).get_movement_cost(); //шаг клетки
    }
    return 9999; //стена
}

template <class LevelGenerator, class Visual>
std::string Game<LevelGenerator, Visual>::get_generator_type(){
    if (std::is_same_v<LevelGenerator, FixedLevelGenerator>){
        return "Fixed";
    }
    else if (std::is_same_v<LevelGenerator, RandomLevelGenerator<8>>){
        return "Random";
    }
    else{
        return "Infinite";
    }
}

template <class LevelGenerator, class Visual>
bool Game<LevelGenerator, Visual>::save_current_game(int steps_left){
    this->render.render_load_game();
    int slot = this->controller.get_number();
    if (slot == 0){
        return false;
    }

    SaveLoadSystem::SaveMetadata metadata;
    metadata.generator_type = this->get_generator_type();
    metadata.generator_progress = this->current_level;
    metadata.player_turn_in_progress = true;
    metadata.steps_left = steps_left;
    metadata.difficulty_level = this->difficulty.get_difficulty_level();
    metadata.modifiers = this->difficulty.get_modifier_ids();
    metadata.ability_used_this_turn = this->ability_used_this_turn;
    if (!this->save_load.save_game(slot, this->game_state, metadata)){
        this->render.render_message("Could not save the game.\n");
        return false;
    }
    this->render.render_message("Game saved.\n");
    return true;
}

template <class LevelGenerator, class Visual>
bool Game<LevelGenerator, Visual>::load_current_game(){
    this->render.render_load_game();
    int slot = this->controller.get_number();
    if (slot == 0){
        return false;
    }

    GameState loaded_state(Field(), {0, 0});
    SaveLoadSystem::SaveMetadata metadata;
    if (!this->save_load.load_game(slot, loaded_state, metadata) || !this->load_saved_game(std::move(loaded_state), metadata)){
        this->render.render_message("Could not load this save.\n");
        return false;
    }
    this->loaded_during_player_turn = true;
    this->render.render_message("Game loaded.\n");
    return true;
}

template <class LevelGenerator, class Visual>
bool Game<LevelGenerator, Visual>::load_saved_game(GameState&& loaded_state, SaveLoadSystem::SaveMetadata metadata){
    if (metadata.generator_type != this->get_generator_type()){
        return false;
    }

    int previous_progress = this->current_level;
    if (!this->level_generator.restore_progress(metadata.generator_progress)){
        this->level_generator.restore_progress(previous_progress);
        return false;
    }
    this->game_state = std::move(loaded_state);
    this->current_level = metadata.generator_progress;
    this->resume_player_turn = metadata.player_turn_in_progress;
    this->resume_steps_left = metadata.steps_left;
    this->difficulty.restore(metadata.difficulty_level, metadata.modifiers);
    this->ability_used_this_turn = metadata.ability_used_this_turn;
    this->game_was_loaded = true;
    return true;
}

template <class LevelGenerator, class Visual>
void Game<LevelGenerator, Visual>::run(){
    if (!this->game_was_loaded && !this->start_game()){
        return;
    }
    this->update_visibility();
    this->render.render_guide();
    if (!this->game_was_loaded){
        this->current_level = 1;
    }

    while (true){
        if (!this->player_turn()){
            return;
        }
        if (this->loaded_during_player_turn){
            this->loaded_during_player_turn = false;
            continue;
        }
        this->game_state.remove_dead(movement);
        if (this->game_state.win()){
            Robot* previous_player = &this->game_state.get_player();
            if (!this->level_generator.generate_next(this->game_state, previous_player, this->difficulty.has_modifier(DifficultyModifier::KeepStatusesBetweenLevels))){
                if (this->level_generator.get_error().empty()){
                    this->render.render_won();
                }
                else{
                    this->render.render_message("Could not generate the next level.\n");
                    this->render.render_message(this->level_generator.get_error());
                }
                return;
            }
            this->current_level++;
            this->apply_enemy_difficulty();
            this->update_visibility();
            continue;
        }
        this->enemy_spawn();
        this->enemy_turn();
        this->game_state.remove_dead(movement);
        if (this->game_state.game_over()){
            this->render.render_game_over();
            return;
        }
        for (auto& robot: game_state.get_robots()){
            robot.restore_energy(10);
        }
    }
}

template class Game<FixedLevelGenerator, StandardVisual>;
template class Game<FixedLevelGenerator, CustomVisual>;
template class Game<RandomLevelGenerator<8>, StandardVisual>;
template class Game<RandomLevelGenerator<8>, CustomVisual>;
template class Game<InfiniteLevelGenerator, StandardVisual>;
template class Game<InfiniteLevelGenerator, CustomVisual>;