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
        GIT_TAG master
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(imgui-sfml)

add_executable(Abracadabra main.cpp
        CharacterFactory.cpp
        CharacterFactory.h
        Evil.cpp
        Evil.h
        Paladin.cpp
        Paladin.h
        Player.cpp
        Player.h
        Spell.cpp
        Spell.h
        Warrior.cpp
        Warrior.h
        Weapon.cpp
        Weapon.h
        Wizard.cpp
        Wizard.h
        NPC.cpp
        NPC.h
        IGameeEventListener.cpp
        IGameeEventListener.h
        IGameeEventListener.h
        GameLog.h
        GameLog.cpp
        GameLog.cpp
        GameStatistics.cpp
        GameStatistics.h
        GameStatistics.h
        GameEvents.cpp
        GameEvents.h
)

target_link_libraries(Abracadabra PRIVATE ImGui-SFML::ImGui-SFML)
