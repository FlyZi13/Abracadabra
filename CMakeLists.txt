cmake_minimum_required(VERSION 4.1)
project(Abracadabra)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(BUILD_SHARED_LIBS OFF)

include(FetchContent)

FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.2
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(SFML)

FetchContent_Declare(
        imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui.git
        GIT_TAG v1.91.9b
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(imgui)

set(IMGUI_DIR ${imgui_SOURCE_DIR})
set(IMGUI_SFML_FIND_SFML OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
        imgui-sfml
        GIT_REPOSITORY https://github.com/SFML/imgui-sfml.git
        GIT_TAG v3.0
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(imgui-sfml)

add_library(GameLogic STATIC
        Characters/CharacterFactory.cpp
        Characters/Evil.cpp
        Characters/NPC.cpp
        Characters/Paladin.cpp
        Characters/Warrior.cpp
        Characters/Wizard.cpp
        Items/Spell.cpp
        Items/Weapon.cpp
        Player/Player.cpp
        Game/Events/GameEvents.cpp
        Game/Events/GameLog.cpp
        Game/Events/GameStatistics.cpp
        Game/Battle.cpp
)
target_include_directories(GameLogic PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(Abracadabra
        main.cpp
        Game/Game.cpp
        UI/TitleScreen.cpp
        UI/MainMenu.cpp
        UI/CharacterCreation.cpp
        UI/CharacterInfo.cpp
        UI/StoryScreen.cpp
        UI/BattleScreen.cpp
)

target_link_libraries(Abracadabra PRIVATE GameLogic ImGui-SFML::ImGui-SFML)

include(CTest)
if(BUILD_TESTING)
    add_executable(GameTests Tests/GameTests.cpp)
    target_link_libraries(GameTests PRIVATE GameLogic)
    add_test(NAME GameTests COMMAND GameTests)
endif()

add_executable(SceneEditor
        SceneEditor/src/main.cpp
        SceneEditor/src/Circle.cpp
        SceneEditor/src/Rectangle.cpp
)

target_include_directories(SceneEditor PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/SceneEditor/src)
target_link_libraries(SceneEditor PRIVATE ImGui-SFML::ImGui-SFML)
