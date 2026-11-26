#ifndef ABRACADABRA_WIZARD_H
#define ABRACADABRA_WIZARD_H

#include "NPC.h"
#include "Spell.h"
#include <string>
#include <vector>

using namespace std;

class Wizard : virtual public NPC {
protected:
    short intellect {29};
    vector<Spell> spells;

public:
    Wizard();
    Wizard(string name, unsigned int lvl = 1);

    void Create() override;
    void GetInfo() override;
    void SayDeath() override;
    const char* GetClassName() const override;
    void SetEquipmentQuality(WeaponQuality quality) override;
    void LearnSpell();
    void Recalculate();

    ~Wizard() override;
};

#endif //ABRACADABRA_WIZARD_H
