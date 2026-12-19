#ifndef ABRACADABRA_GAMESTATISTICS_H
#define ABRACADABRA_GAMESTATISTICS_H

#include "Game/IGameeEventListener.h"

class  GameStatistics : public IGameeEventListener {

private:
    unsigned int LvlUps = 0; //сколько уровнй повысили за игровую сессию

public:
    void OnLvlUp(const std::string &name, int lvl) override;
    void Show() const;
    unsigned int GetLvlUps() const;
};


#endif //ABRACADABRA_GAMESTATISTICS_H
