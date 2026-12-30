#include "Characters/Warrior.h"
#include <iostream>
#include "Game/SaveData.h"
#include <utility>
#include <iomanip>
#include <istream>
#include <ostream>
#include <cstddef>
#include <algorithm>

using namespace std;

Warrior::Warrior()
{
    damage = 20;
    baseHealth = 30;
    health = baseHealth;
    armor = 15;
}

Warrior::Warrior(string name, unsigned int level) : Warrior()
{
    this->name = std::move(name);
    for (unsigned int i = 1; i < level; ++i)
        LvlUp();
}

void Warrior::Create()
{
    cout << "Вы создали война\nЗадайте имя игрока: ";
    cin >> name;

    GetInfo();
    GetWeapon();
}

void Warrior::GetInfo()
{
    NPC::GetInfo();
    cout << "Сила " << strength << endl;
}

void Warrior::GetWeapon()
{
    Weapon weapon;
    weapon.damage = 1;
    weapon.name = "Кулаки";
    weapons.push_back(weapon);

    cout << name << " взял в руки оружие " << weapons[0].name << endl;
    cout << "Добавка к урона = " << weapons[0].damage << endl;
}

void Warrior::AddWeapon(const std::string& weaponName, unsigned int weaponDamage)
{
    Weapon weapon;
    weapon.name = weaponName;
    weapon.damage = weaponDamage;
    weapons.push_back(std::move(weapon));
}

const std::vector<Weapon>& Warrior::GetWeapons() const
{
    return weapons;
}

short Warrior::GetStrength() const
{
    return strength;
}

void Warrior::Recalculate()
{
    damage += (1 + lvl * strength * 0.1);
    health += (1 + lvl * strength * 0.1);
    armor += (1 + lvl * strength * 0.1);
}

Warrior::~Warrior() {}

void Warrior::SayDeath()
{
    cout << name << " пал смертью храбрых\n";
}

const char* Warrior::GetClassName() const
{
    return "Воин";
}

void Warrior::SetEquipmentQuality(WeaponQuality quality)
{
    if (weapons.empty())
        GetWeapon();
    weapons.front().quality = quality;
    NPC::SetEquipmentQuality(quality);
}

void Warrior::SortWeapons()
{

    std::sort(weapons.begin(), weapons.end());
}

CharacterClass Warrior::GetCharacterClass() const
{
    return CharacterClass::Warrior;
}

void Warrior::SaveWarrior(std::ostream& out) const
{
    out << strength << '\n' << weapons.size() << '\n';
    for (const Weapon& weapon : weapons)
    {
        out << std::quoted(weapon.name) << ' ' << weapon.damage << ' ' << static_cast<int>(weapon.quality) << '\n';
    }
}

bool Warrior::LoadWarrior(std::istream& in)
{
    std::size_t count = 0;
    if (!(in >> strength >> count) || count > 1000)
        return false;

    weapons.clear();
    for (std::size_t i = 0; i < count; ++i)
    {
        Weapon weapon;
        int quality = 0;
        if (!(in >> std::quoted(weapon.name)) || !ReadUnsigned(in, weapon.damage) ||
            !(in >> quality) || quality < 0 || quality > 4)
            return false;
        weapon.quality = static_cast<WeaponQuality>(quality);
        weapons.push_back(std::move(weapon));
    }
    return true;
}

void Warrior::Save(std::ostream& out) const
{
    NPC::Save(out);
    SaveWarrior(out);
}

bool Warrior::Load(std::istream& in)
{
    return NPC::Load(in) && LoadWarrior(in);
}
