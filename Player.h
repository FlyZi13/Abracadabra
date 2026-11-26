#ifndef ABRACADABRA_PLAYER_H
#define ABRACADABRA_PLAYER_H

#include "NPC.h"
#include <memory>

using namespace std;

class Player {
private:
    unique_ptr<NPC> currentCharacter {nullptr};

public:
    void Create(unique_ptr<NPC> character);
    unique_ptr<NPC> GetCharacter();
    NPC* PeekCharacter() const;
    void GetInfo();
};

#endif //ABRACADABRA_PLAYER_H
