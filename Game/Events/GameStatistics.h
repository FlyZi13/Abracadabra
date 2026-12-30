#pragma once

#include "Game/Events/IGameEventListener.h"

class GameStatistics : public IGameEventListener
{

private:
    unsigned int LvlUps = 0;

public:
    void OnLvlUp(const std::string& name, int lvl) override;
    void Show() const;
    unsigned int GetLvlUps() const;
};
