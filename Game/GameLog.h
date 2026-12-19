#ifndef ABRACADABRA_GAMELOG_H
#define ABRACADABRA_GAMELOG_H

#include "Game/IGameeEventListener.h"

class GameLog : public IGameeEventListener {
    public:
    void OnLvlUp(const std::string& name, int lvl) override;
};

#endif //ABRACADABRA_GAMELOG_H
