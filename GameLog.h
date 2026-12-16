#ifndef ABRACADABRA_GAMELOG_H
#define ABRACADABRA_GAMELOG_H

#include "IGameeEventListener"
#include "IGameeEventListener.h"

class GameLog : public IGameeEventListener {
    public:
    void OnlvlUp(const std::string& name, int lvl) override;
}

#endif //ABRACADABRA_GAMELOG_H