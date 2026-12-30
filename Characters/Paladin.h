#pragma once

#include "Characters/Warrior.h"
#include "Characters/Wizard.h"
#include <iosfwd>

using namespace std;

class Paladin : public Warrior, public Wizard
{
public:
    Paladin();
    explicit Paladin(string name);

    void Create() override;
    void GetInfo() override;
    void SayDeath() override;
    const char* GetClassName() const override;
    void SetEquipmentQuality(WeaponQuality quality) override;
    CharacterClass GetCharacterClass() const override;
    void Save(std::ostream& out) const override;
    bool Load(std::istream& in) override;

    ~Paladin() override;
};
