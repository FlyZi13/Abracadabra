#include "Game/Events/GameEvents.h"
#include "Game/Events/IGameEventListener.h"

void GameEvents::Subscribe(IGameEventListener& listener)
{
    listeners.push_back(&listener);
}

void GameEvents::NotifyLvlUp(const std::string& name, int lvl)
{
    for (IGameEventListener* listener : listeners)
    {
        listener->OnLvlUp(name, lvl);
    }
}
