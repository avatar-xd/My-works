cmake_minimum_required(VERSION 3.12)
project(RobotGame VERSION 3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(game
    main.cpp
    game_launcher.cpp
    cell.cpp
    map_data.cpp
    map_generator.cpp
    slow_status.cpp
    overload_status.cpp
    burn_status.cpp
    shield_status.cpp
    attack_boost_status.cpp
    item_drop_status.cpp
    status_factory.cpp
    area_strike_ability.cpp
    ranged_strike_ability.cpp
    heal_ability.cpp
    teleport_ability.cpp
    ability_factory.cpp
    health_potion_item.cpp
    energy_cell_item.cpp
    attack_booster_item.cpp
    item_factory.cpp
    inventory.cpp
    robot.cpp
    robot_factory.cpp
    enemy_ai.cpp
    difficulty_settings.cpp
    game_engine.cpp
    game_serializer.cpp
    fixed_levels_strategy.cpp
    endless_levels_strategy.cpp
    input_handler.cpp
    standard_render_strategy.cpp
    file_render_strategy.cpp
    single_file_log_sink.cpp
    split_file_log_sink.cpp
)
