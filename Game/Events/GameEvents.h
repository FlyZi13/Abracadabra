#pragma once

#include <vector>
#include "Game/Events/IGameEventListener.h"

class GameEvents
{
private:
    std::vector<IGameEventListener*> listeners;

public:
    void Subscribe(IGameEventListener& listener);
    void NotifyLvlUp(const std::string& name, int lvl);
};
