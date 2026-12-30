#include "Game/Game.h"
#include "UI/Screens.h"
#include <imgui-SFML.h>
#include <imgui.h>
#include <algorithm>
#include <filesystem>

int Game::Run()
{
    window.setFramerateLimit(60);
    if (!ImGui::SFML::Init(window))
        return 1;

    LoadResources();
    gameEvents.Subscribe(gameLog);
    gameEvents.Subscribe(gameStatistics);
    clock.restart();
    while (window.isOpen() && currentState != GameState::Exit)
    {
        HandleEvents();
        if (currentState == GameState::Exit)
            break;
        Update();
        Render();
    }
    ImGui::SFML::Shutdown();
    return 0;
}

void Game::LoadResources()
{
    const auto assets = std::filesystem::path(__FILE__).parent_path().parent_path() / "assets";
    auto fonts = assets / "fonts";
    if (!std::filesystem::exists(fonts / "Arial.ttf") || !std::filesystem::exists(fonts / "Georgia.ttf"))
        fonts = "/System/Library/Fonts/Supplemental";

    const auto arial = (fonts / "Arial.ttf").string();
    const auto georgia = (fonts / "Georgia.ttf").string();
    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->Clear();
    io.Fonts->AddFontFromFileTTF(arial.c_str(), 18.0f, nullptr, io.Fonts->GetGlyphRangesCyrillic());
    titleFont = io.Fonts->AddFontFromFileTTF(georgia.c_str(), 74, nullptr, io.Fonts->GetGlyphRangesCyrillic());
    buttonFont = io.Fonts->AddFontFromFileTTF(georgia.c_str(), 32, nullptr, io.Fonts->GetGlyphRangesCyrillic());
    (void)ImGui::SFML::UpdateFontTexture();

    auto backgroundPath = assets / "images/forest.png";
    hasBackground = landscape.loadFromFile(backgroundPath);
}

void Game::HandleEvents()
{
    while (const auto event = window.pollEvent())
    {
        ImGui::SFML::ProcessEvent(window, *event);
        if (event->is<sf::Event::Closed>())
            currentState = GameState::Exit;
    }
}

void Game::Update()
{
    ImGui::SFML::Update(window, clock.restart());
}

void Game::DrawBackground()
{
    sf::Sprite background(landscape);
    sf::Vector2f screen(window.getSize());
    sf::Vector2f image(landscape.getSize());
    float scale = std::max(screen.x / image.x, screen.y / image.y);
    background.setScale({scale, scale});
    background.setPosition((screen - image * scale) / 2.f);
    if (screen.x > 0 && screen.y > 0)
    {
        window.setView(sf::View(screen / 2.f, screen));
        window.draw(background);
    }
}

void Game::Render()
{
    window.clear(sf::Color(30, 30, 40));
    if (currentState == GameState::Title && hasBackground)
        DrawBackground();

    switch (currentState)
    {
    case GameState::Title:
        ShowTitleScreen(player, currentState, titleFont, buttonFont);
        break;

    case GameState::MainMenu:
        ShowMainMenu(player, currentState, battle);
        break;

    case GameState::Battle:
        ShowBattle(*player.PeekCharacter(), battle, currentState, gameEvents);
        break;

    case GameState::CharacterCreation:
        CreateHero(player, currentState);
        break;

    case GameState::Story:
        ShowStory(player, currentState);
        break;

    case GameState::CharacterInfo:
        ShowHeroInfo(player, currentState, gameEvents, gameStatistics);
        break;

    case GameState::Exit:
        break;
    }

    ImGui::SFML::Render(window);
    window.display();
}
