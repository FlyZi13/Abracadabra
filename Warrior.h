#ifndef ABRACADABRA_WARRIOR_H
#define ABRACADABRA_WARRIOR_H

#include "NPC.h"
#include "Weapon.h"
#include <string>
#include <vector>

using namespace std;

class Warrior : virtual public NPC {
protected:
    short strenght {21};
    vector<Weapon> weapons;

public:
    Warrior();
    Warrior(string name, unsigned int lvl = 1);

    void Create() override;
    void GetInfo() override;
    void SayDeath() override;
    const char* GetClassName() const override;
    void SetEquipmentQuality(WeaponQuality quality) override;
    void GetWeapon();
    void Recalculate();
    ~Warrior() override;

    void SortWeapons();
};

#endif //ABRACADABRA_WARRIOR_H
