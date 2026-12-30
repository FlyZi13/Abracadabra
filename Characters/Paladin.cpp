#include "Characters/Paladin.h"
#include <utility>
#include <iostream>
#include <istream>
#include <ostream>

using namespace std;

Paladin::Paladin()
{
    intellect = 25;
    strength = 19;
    baseHealth = 25;
    health = baseHealth;
    damage = 25;
}

Paladin::Paladin(string name) : Paladin()
{
    this->name = std::move(name);
}

void Paladin::Create()
{
    cout << "Вы создали Паладина\nЗадайте имя игрока: ";
    cin >> name;

    GetInfo();
    LearnSpell();
    GetWeapon();
}

void Paladin::GetInfo()
{
    NPC::GetInfo();
    cout << "Сила: " << strength << endl;
    cout << "Интеллект: " << intellect << endl;
}

Paladin::~Paladin() {}

void Paladin::SayDeath()
{
    cout << name << " отправляется к праотцам\n";
}

const char* Paladin::GetClassName() const
{
    return "Паладин";
}

void Paladin::SetEquipmentQuality(WeaponQuality quality)
{
    if (weapons.empty())
        GetWeapon();
    if (spells.empty())
        LearnSpell();
    weapons.front().quality = quality;
    spells.front().quality = quality;
    NPC::SetEquipmentQuality(quality);
}

CharacterClass Paladin::GetCharacterClass() const
{
    return CharacterClass::Paladin;
}

void Paladin::Save(std::ostream& out) const
{
    NPC::Save(out);
    SaveWarrior(out);
    SaveWizard(out);
}

bool Paladin::Load(std::istream& in)
{
    return NPC::Load(in) && LoadWarrior(in) && LoadWizard(in);
}
