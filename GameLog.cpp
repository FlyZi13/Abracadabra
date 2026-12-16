#include "GameLog.h"
#include <iostream>

void GameLog::OnlvlUp(const std::string &name, int lvl) {
    std::cout << "[LOG]" << name << "достижения уровня" << lvl << '\n';
}