#ifndef ABRACADABRA_PLAYER_H
#define ABRACADABRA_PLAYER_H

#include "Characters/NPC.h"
#include <memory>
#include <string>

using namespace std;

class Player {
private:
    unique_ptr<NPC> currentCharacter {nullptr};

public:
    void Create(unique_ptr<NPC> character);
    unique_ptr<NPC> GetCharacter();
    NPC* PeekCharacter() const;
    void GetInfo();
    bool Save(const std::string& filename) const;
    bool Load(const std::string& filename);
};

#endif //ABRACADABRA_PLAYER_H
