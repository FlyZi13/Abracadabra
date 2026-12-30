#pragma once
#include "Game/Battle.h"
#include "Game/GameState.h"
#include "Game/Events/GameLog.h"
#include "Game/Events/GameStatistics.h"
#include "Player/Player.h"
#include <SFML/Graphics.hpp>

struct ImFont;

class Game
{
public:
    int Run();

private:
    void LoadResources();
    void HandleEvents();
    void Update();
    void Render();
    void DrawBackground();

    sf::RenderWindow window{sf::VideoMode({1000, 700}), sf::String(U"Абракадабра")};
    sf::Clock clock;
    sf::Texture landscape;
    bool hasBackground = false;
    ImFont* titleFont = nullptr;
    ImFont* buttonFont = nullptr;

    GameState currentState = GameState::Title;
    Player player;
    Battle battle;
    GameLog gameLog;
    GameStatistics gameStatistics;
    GameEvents gameEvents;
};
