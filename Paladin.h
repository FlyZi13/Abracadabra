#ifndef ABRACADABRA_PALADIN_H
#define ABRACADABRA_PALADIN_H

#include "Warrior.h"
#include "Wizard.h"

using namespace std;

class Paladin : public Warrior, public Wizard {
public:
    Paladin();

    void Create() override;
    void GetInfo() override;
    void SayDeath() override;

    ~Paladin() override;
};

#endif //ABRACADABRA_PALADIN_H
