#ifndef ABRACADABRA_NPC_H
#define ABRACADABRA_NPC_H

#include <memory>
#include <string>
#include "WeaponQuality.h"

using namespace std;

class GameEvents;

class NPC {
protected:
    string name {"npc"};
    unsigned int damage {2};
    unsigned int health {10};
    short lvl = 1;
    unsigned int armor = 5;
    WeaponQuality equipmentQuality {WeaponQuality::Common};

private:
    bool isEnemy = true;

public:
    unsigned int GetDamage() const;
    unsigned int GetHealth() const;
    short GetLevel() const;
    unsigned int GetArmor() const;
    void SetHealth(unsigned int health);
    virtual void GetInfo();
    virtual void Create();
    virtual void SayDeath();
    virtual const char* GetClassName() const;
    const char* GetName() const;
    virtual void SetEquipmentQuality(WeaponQuality quality);
    WeaponQuality GetEquipmentQuality() const;
    void LvlUp(GameEvents& events);

    void Recalculate();

    friend void takeDamage(unique_ptr<NPC> npc, unsigned int damage);

    bool operator<(const NPC& other) const;
    bool operator>(const NPC& other) const;
    bool operator<=(const NPC& other) const;
    bool operator>=(const NPC& other) const;

    virtual ~NPC();
};

void takeDamage(unique_ptr<NPC> npc, unsigned int damage);

#endif //ABRACADABRA_NPC_H
