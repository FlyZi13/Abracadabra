#ifndef ABRACADABRA_WARRIOR_H
#define ABRACADABRA_WARRIOR_H

#include "Characters/NPC.h"
#include "Items/Weapon.h"
#include <string>
#include <iosfwd>
#include <vector>

using namespace std;

class Warrior : virtual public NPC {
protected:
    short strenght {21};
    vector<Weapon> weapons;

public:
    Warrior();
    Warrior(string name, unsigned int level = 1);

    void Create() override;
    void GetInfo() override;
    void SayDeath() override;
    const char* GetClassName() const override;
    void SetEquipmentQuality(WeaponQuality quality) override;
    void GetWeapon();
    void AddWeapon(const std::string& name, unsigned int damage);
    const std::vector<Weapon>& GetWeapons() const;
    short GetStrength() const;
    void Recalculate();
    ~Warrior() override;

    void SortWeapons();
    CharacterClass GetCharacterClass() const override;
    void Save(std::ostream& out) const override;
    bool Load(std::istream& in) override;

protected:
    void SaveWarrior(std::ostream& out) const;
    bool LoadWarrior(std::istream& in);
};

#endif //ABRACADABRA_WARRIOR_H
