#include "Game.h"

std::mt19937 gen(std::random_device{}());

Game::Game(): game_state(Field()) {}

void Game::start_game(){
    std::uniform_int_distribution<> dis(0, 1);
    
    Field& field = this->game_state.get_field();
    
    field.get_cell(2, 2).set_cell_type(CellType::Blocked);
    field.get_cell(3, 2).set_cell_type(CellType::Blocked);
    field.get_cell(4, 2).set_cell_type(CellType::Blocked);

    field.get_cell(2, 4).set_cell_type(CellType::Slowing_2_steps);
    field.get_cell(3, 4).set_cell_type(CellType::Slowing_3_steps);
    field.get_cell(4, 4).set_cell_type(CellType::Slowing_2_steps);

    Robot::Robot_stats player_stats{100, 20, 20, 50, 3, 4, true};
    this->game_state.add_robot(Robot(player_stats), {3, 3});

    Robot::Robot_stats enemy_stats{40, 10, 10, 50, 2, 1, false};
    this->game_state.add_robot(Robot(enemy_stats), {8, 4});
    this->game_state.add_robot(Robot(enemy_stats), {8, 6});
    
    for (int i = 1; i < this->game_state.get_robots().size(); i++){
        Robot& enemy = this->game_state.get_robots()[i];
        switch(dis(gen)){
            case 0: {
                enemy.add_ability(std::make_unique<Healing>());
                break;
            }
            case 1: {
                enemy.add_ability(std::make_unique<Teleportation>());
                break;
            }
        }
    }

    this->game_state.add_factory(Factory(3, 60), {0, 7});

    //////////

    std::uniform_int_distribution<> dis_percent(1, 100);
    for (int y = 0; y < field.get_height(); y++){
        for (int x = 0; x < field.get_width(); x++){
            Cell& cell = field.get_cell(x, y);
            if (cell.is_passable() && cell.is_free()){
                int rand = dis_percent(gen);
                if (rand <= 10){
                    cell.add_status(create_random_status());
                    cell.add_status(create_random_status());
                }
                else if (rand <= 30){
                    cell.add_status(create_random_status());
                }
            }
        }
    }

    //////////

    std::cout << "Choose starting ability: 0 - Blow around, 1 - Long strike, 2 - Healing, 3 - Teleportation\n\n";
    int choice;
    auto& player = game_state.get_player();
    std::cin >> choice;
    if (choice < 0 || choice > 3) {
        std::cout << "Invalid choice. The ability is chosen randomly.\n";
        std::uniform_int_distribution<> dis_player(0, 3); 
        choice = dis_player(gen);
    }
    switch(choice){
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
}

void Game::update_visibility(){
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

bool Game::player_turn(){
    auto& player = this->game_state.get_player();
    player.process_status_turn_start();
    if (!player.is_alive()){
        return true;
    }
    int speed = this->game_state.get_player().get_speed();
    int steps_left = speed;

    while (steps_left > 0){
        this->render.render_game(game_state);
        std::cout << "Steps left: " << steps_left << '/' << speed << '\n' << '\n';
        Action action = this->controller.get_action();
        int movement_cost = 0;
        int begin_rank = player.get_rank();
        
        switch(action){
            case Action::MoveUp:{
                movement_cost = this->move_or_interaction(player, Direction::Up);
                break;
            }
            case Action::MoveDown:{
                movement_cost = this->move_or_interaction(player, Direction::Down);
                break;
            }
            case Action::MoveLeft:{
                movement_cost = this->move_or_interaction(player, Direction::Left);
                break;
            }
            case Action::MoveRight:{
                movement_cost = this->move_or_interaction(player, Direction::Right);
                break;
            }
            case Action::Ability:{
                this->ability_use(player);
                this->update_visibility();
                break;
            }
            case Action::Inventory:{
                this->item_use(player);
                break;
            }
            case Action::ChangeMode:{
                this->render.mode_switch();
                break;
            }
            case Action::Skip:{
                player.process_status_turn_end();
                return true;
            }
            case Action::Exit:{
                return false;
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
            std::cout << "Cell is blocked\n";
        }
        else{
            steps_left -= movement_cost;
        }
    }
    player.process_status_turn_end();
    return true;
}

std::unique_ptr<Status> Game::create_random_status(){
    std::uniform_int_distribution<> dis(0, 4);
    switch(dis(gen)){
        case 0:
            return std::make_unique<Slowdown>(1);
        case 1:
            return std::make_unique<Overload>();
        case 2:
            return std::make_unique<Burning>(3);
        case 3:
            return std::make_unique<Shield>(15);
        case 4:
            return std::make_unique<ItemObtaining>();
    }
    return nullptr;
}

std::unique_ptr<Item> Game::create_random_item(){
    std::uniform_int_distribution<> dis(0, 2);
    switch(dis(gen)){
        case 0:
            return std::make_unique<Wrench>();
        case 1:
            return std::make_unique<Batteries>();
        case 2:
            return std::make_unique<MachineGun>();
    }
    return nullptr;
}

void Game::ability_use(Robot& robot){
    if (robot.is_overloaded()){
        std::cout << "Robot is overloaded!\n";
        robot.spend_energy(20);
        return;
    }
    auto& abilities = robot.get_abilities();
    std::cout << "Choose ability:\n";
    for (int i = 0; i < abilities.size(); i++){
        std::cout << i << " - " << abilities[i]->get_name() << "(Cost: " << abilities[i]->get_energy_cost() << ")\n";
    }
    std::cout << "9 - Cancel.\n";
    int choice;
    std::cin >> choice;
    if (choice >= 0 && choice < abilities.size()){
        auto ability = abilities[choice].get();
        std::pair<int, int> target_pos = {0, 0};
        if (ability->has_target()){
            std::cout << "Enter X coord: ";
            std::cin >> target_pos.first;
            std::cout << "Enter Y coord: ";
            std::cin >> target_pos.second;
        }
        if (ability->can_use(robot, this->game_state, target_pos)){
            ability->use_ability(robot, this->game_state, target_pos);
        }
        else{
            std::cout << "You cannot use this ability.\n";
        }
    }
}

void Game::item_use(Robot& robot){
    auto& inventory = robot.get_inventory();
    if (!inventory){
        return;
    }
    auto& items = inventory->get_items();
    if (items.empty()){
        std::cout << "Inventory is empty!\n";
        return;        
    }
    std::cout << "Inventory:\n";
    for (int i = 0; i < items.size(); i++){
        std::cout << i << " - " << items[i]->get_name() << "\n";
    }
    std::cout << "9 - Cancel.\n";
    int choice;
    std::cin >> choice;
    if (choice >= 0 && choice < items.size()){
        inventory->use_item(choice, robot);
    }
}

void Game::level_up(){
    Robot& player = this->game_state.get_player();
    auto& abilities = player.get_abilities();
    std::vector<std::unique_ptr<Ability>> all_abilities;
    all_abilities.push_back(std::make_unique<BlowAround>());
    all_abilities.push_back(std::make_unique<LongStrike>());
    all_abilities.push_back(std::make_unique<Healing>());
    all_abilities.push_back(std::make_unique<Teleportation>());

    std::cout << "Level up! Your rank now: " << player.get_rank() << ".\n";
    std::cout << "Choose ability to learn or upgrade:\n";
    std::string upgrade_or_learn;
    std::string ability_name;
    for (int i = 0; i < 4; i++){
        bool has_ability = false;
        ability_name = all_abilities[i]->get_name();
        for (auto& abils: abilities){
            if (abils->get_name() == ability_name){
                has_ability = true;
                break;
            }
        }
        if (has_ability){
            upgrade_or_learn = " [Upgrade]\n";
        }
        else{
            upgrade_or_learn = " [Learn]\n";
        }
        std::cout << i << " - " << ability_name << upgrade_or_learn;
    }
        
    int choice = -1;
    std::cin >> choice;
    while (choice < 0 || choice > 3){
        std::cout << "Invalid input. Please, try again.";
        std::cin.clear();
        std::cin >> choice;
    }

    ability_name = all_abilities[choice]->get_name();
    bool upgraded = false;
    for (auto& abils: abilities){
        if (abils->get_name() == ability_name){
            abils->upgrade();
            std::cout << ability_name << " upgraded!\n";
            upgraded = true;
            break;
        }
    }
    if (!upgraded){
        player.add_ability(std::move(all_abilities[choice]));
        std::cout << ability_name << " learned!\n";
    }
}

void Game::enemy_spawn(){
    std::mt19937 gen(std::random_device{}());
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
                        switch(dis(gen)){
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

void Game::enemy_turn(){
    for (auto& robot: this->game_state.get_robots()){
        if (!robot.is_player() && robot.is_alive()){
            robot.process_status_turn_start();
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

int Game::move_or_interaction(Robot& robot, Direction direction){
    auto robot_position = this->game_state.get_robot_pos(&robot);
    std::pair<int, int> neighbor_coord = this->movement.get_neighbor_coord(robot_position, direction);
    Robot* interacting_robot = this->game_state.get_robot(neighbor_coord);
    Factory* interacting_factory = this->game_state.get_factory(neighbor_coord);

    if (interacting_robot){
        robot.interaction(*interacting_robot);
        if (!interacting_robot->is_alive()){
            robot.increase_exp();
        }
        return -1; //на взаимодействии ход заканчивается
    }

    else if (interacting_factory && robot.is_player()){
        interacting_factory->take_damage(robot.get_attack());
        return -1;
    }

    if (this->movement.move(robot_position, direction, this->game_state.get_field())){
        if (robot.is_slowed_down()){
            std::cout << "You cannot move!\n";
            return 0;
        }
        Cell& cell = this->game_state.get_field().get_cell(neighbor_coord);
        auto status = cell.take_random_status();
        if (status && status->take_something()){
            if (robot.is_player()){
                auto item = this->create_random_item();
                auto item_name = item->get_name();
                robot.add_item(std::move(item));
                std::cout << "You found item - " << item_name << "!\n";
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

void Game::run(){
    this->start_game();
    this->update_visibility();
    std::cout << "Controls: WASD - move/interaction, T - skip turn, U - use ability, I - inventory, V - change render mode, L - exit\n";
    std::cout << "Guide: x - empty cell, # - blocked cell, ~ - slowing cell (move - 2 steps), * - slowing cell (move - 3 steps),\n";
    std::cout << "P - player robot, E - enemy robots, F - factory, f - broken factory.\n\n";

    while (true){
        if (!this->player_turn()){
            return;
        }
        this->game_state.remove_dead(movement);
        if (this->game_state.win()){
            std::cout << "You won!";
            return;
        }
        this->enemy_spawn();
        this->enemy_turn();
        this->game_state.remove_dead(movement);
        if (this->game_state.game_over()){
            std::cout << "You lose!";
            return;
        }
        for (auto& robot: game_state.get_robots()){
            robot.restore_energy(10);
        }
    }
}