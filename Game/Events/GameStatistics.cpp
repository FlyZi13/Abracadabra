#include "Game/Events/GameStatistics.h"
#include <iostream>

void GameStatistics::OnLvlUp(const std::string&, int)
{
    ++LvlUps;
}

void GameStatistics::Show() const
{
    std::cout << "Повышение уровня: " << LvlUps << '\n';
}

unsigned int GameStatistics::GetLvlUps() const
{
    return LvlUps;
}
