cmake_minimum_required(VERSION 3.16)

project(rpg_game LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(SOURCES
    main.cpp
    Game.cpp
    StateMachine.cpp
    Menu.cpp
    Inventory.cpp
    ImageLoader.cpp
    Button.cpp
    Mouse.cpp
    GamePlay.cpp
    KeyBoard.cpp
    MapLoader.cpp
    Area.cpp
    Animation.cpp

    areas/EverGreenVillage.cpp
    areas/Dunes.cpp
    GameMobs/RollieTik.cpp
    maps/editor.cpp

    Tile.cpp
    Object.cpp
    Player.cpp
    Stats.cpp
    utilities.cpp
    SaveFile.cpp
    Entity.cpp
    Item.cpp
    TextBox.cpp
    Collision.cpp
    Camera.cpp
    NPC.cpp
    pch.cpp
    NpcLoader.cpp
    EventTrigger.cpp
    Timer.cpp
    Mob.cpp
    luaReader.cpp
    ShadowDrawer.cpp
)
add_executable(app ${SOURCES})

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

target_link_libraries(app PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    ${CMAKE_SOURCE_DIR}/lua54.lib
)