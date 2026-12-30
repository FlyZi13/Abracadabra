#pragma once

#include "Game/Events/IGameEventListener.h"

class GameLog : public IGameEventListener
{
public:
    void OnLvlUp(const std::string& name, int lvl) override;
};
