#include "Warrior.h"
#include <iostream>
#include <utility>
#include "algorithm"

using namespace std;

Warrior::Warrior() {
    damage = 20;
    health = 30;
    armor = 15;
}

Warrior::Warrior(string name, unsigned int lvl) {
    this->name = std::move(name);
    for (size_t i = 0; i < lvl - 1; i++) {
        LvlUp();
    }
    this->lvl = lvl;
}

void Warrior::Create() {
    cout << "Вы создали война\nЗадайте имя игрока: ";
    cin >> name;

    GetInfo();
    GetWeapon();
}

void Warrior::GetInfo() {
    NPC::GetInfo();
    cout << "Сила " << strenght << endl;
}

void Warrior::GetWeapon() {
    Weapon weapon;
    weapon.damage = 1;
    weapon.name = "Кулаки";
    weapons.push_back(weapon);

    cout << name << " взял в руки оружие " << weapons[0].name << endl;
    cout << "Добавка к урона = " << weapons[0].damage << endl;
}

void Warrior::Recalculate() {
    damage += (1 + lvl * strenght * 0.1);
    health += (1 + lvl * strenght * 0.1);
    armor += (1 + lvl * strenght * 0.1);
}

Warrior::~Warrior() {
}

void Warrior::SayDeath() {
    cout << name << " пал смертью храбрых\n";
}

const char* Warrior::GetClassName() const {
    return "Warrior";
}

void Warrior::SetEquipmentQuality(WeaponQuality quality) {
    if (weapons.empty())
        GetWeapon();
    weapons.front().quality = quality;
    NPC::SetEquipmentQuality(quality);
}

void Warrior::SortWeapons() {

    std::sort(weapons.begin(), weapons.end());


}
