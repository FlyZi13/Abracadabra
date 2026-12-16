#include "GameEvents.h"
#include "IGameeEventListener.h"

void GameEvents::Subscribe(IGameeEventListener &listener) {
    listeners.push_back(&listener);
}

void GameEvents::NotifyLvlUp(const std::string &name, int) {
    for (IGameeEventListener* listener : listeners) {
        listener->OnLvlUp(name, lvl);
    }

}

