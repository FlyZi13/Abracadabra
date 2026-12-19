#ifndef ABRACADABRA_GAMEEVENTS_H
#define ABRACADABRA_GAMEEVENTS_H

#include <vector>
#include "Game/IGameeEventListener.h"

class GameEvents {
private:
    std::vector<IGameeEventListener*> listeners;
public:
    void Subscribe(IGameeEventListener& listener);
    void NotifyLvlUp(const std::string& name, int lvl);


};


#endif //ABRACADABRA_GAMEEVENTS_H