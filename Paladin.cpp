#include "Paladin.h"
#include <utility>
#include <iostream>

using namespace std;

Paladin::Paladin() {
    intellect = 25;
    strenght = 19;
    health = 25;
    damage = 25;
}

Paladin::Paladin(string name) : Paladin() {
    this->name = std::move(name);
}

void Paladin::Create() {
    cout << "Вы создали Паладина\nЗадайте имя игрока: ";
    cin >> name;

    GetInfo();
    LearnSpell();
    GetWeapon();
}

void Paladin::GetInfo() {
    NPC::GetInfo();
    cout << "Сила: " << strenght << endl;
    cout << "Интеллект: " << intellect << endl;
}

Paladin::~Paladin() {
}

void Paladin::SayDeath() {
    cout << name << " отправляется к праотцам\n";
}

const char* Paladin::GetClassName() const {
    return "Paladin";
}

void Paladin::SetEquipmentQuality(WeaponQuality quality) {
    if (weapons.empty())
        GetWeapon();
    if (spells.empty())
        LearnSpell();
    weapons.front().quality = quality;
    spells.front().quality = quality;
    NPC::SetEquipmentQuality(quality);
}
