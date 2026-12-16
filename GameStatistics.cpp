#include "GameStatistics.h"
#include <iostream>

#include <iostream>
#include <iostream>

void GameStatistics::OnLvlUp(const std::string&, int) {
    ++LvlUps;
}

void GameStatistics::Show() const {
    std::cout << "Повышение уровня: " << LvlUps << '\n';

}