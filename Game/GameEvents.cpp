#include "Game/GameEvents.h"
#include "Game/IGameeEventListener.h"

void GameEvents::Subscribe(IGameeEventListener &listener) {
    listeners.push_back(&listener);
}

void GameEvents::NotifyLvlUp(const std::string &name, int lvl) {
    for (IGameeEventListener* listener : listeners) {
        listener->OnLvlUp(name, lvl);
    }

}

