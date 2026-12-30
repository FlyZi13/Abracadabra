#pragma once
#include "Game/GameState.h"
class NPC;
class Player;
class GameEvents;
class GameStatistics;
struct Battle;
struct ImFont;

void ShowTitleScreen(Player& player, GameState& state, ImFont* titleFont, ImFont* buttonFont);
void ShowMainMenu(Player& player, GameState& currentState, Battle& battle);
void CreateHero(Player& player, GameState& currentState);
void ShowHeroInfo(Player& player, GameState& currentState, GameEvents& gameEvents,
                  const GameStatistics& gameStatistics);
void ShowStory(Player& player, GameState& currentState);
void ShowBattle(NPC& hero, Battle& battle, GameState& state, GameEvents& events);
