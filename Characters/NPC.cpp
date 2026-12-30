#include "Characters/NPC.h"
#include <iostream>
#include <limits>
#include "Game/SaveData.h"
#include <algorithm>
#include <iomanip>
#include <istream>
#include <ostream>

#include "Game/Events/GameEvents.h"

using namespace std;

static unsigned int LevelBonus(int level)
{
    return 1 + level / 10;
}

unsigned int NPC::GetMaxHealth() const
{
    unsigned int maximum = baseHealth;
    for (int level = 2; level <= lvl; ++level)
        maximum += LevelBonus(level);
    return std::max(maximum, health);
}

void NPC::Heal(unsigned int amount)
{
    health += std::min(amount, GetMaxHealth() - health);
}

void NPC::TakeDamage(unsigned int amount)
{
    takeDamage(*this, amount);
}

NPC::~NPC() = default;

void NPC::SayDeath()
{
    cout << name << " погибает\n";
}

const char* NPC::GetClassName() const
{
    return "Персонаж";
}

CharacterClass NPC::GetCharacterClass() const
{
    return CharacterClass::Warrior;
}

const char* NPC::GetName() const
{
    return name.c_str();
}

void NPC::SetEquipmentQuality(WeaponQuality quality)
{
    damage -= std::min(damage, QualityBonus(equipmentQuality));
    equipmentQuality = quality;
    damage += QualityBonus(quality);
}

WeaponQuality NPC::GetEquipmentQuality() const
{
    return equipmentQuality;
}

unsigned int NPC::GetDamage() const
{
    return damage;
}

unsigned int NPC::GetHealth() const
{
    return health;
}

short NPC::GetLevel() const
{
    return lvl;
}

unsigned int NPC::GetArmor() const
{
    return armor;
}

void NPC::SetHealth(unsigned int health)
{
    this->health = health;
}

void NPC::GetInfo()
{
    cout << "Имя: " << name << endl;
    cout << "Здоровье: " << health << endl;
    cout << "Урон: " << damage << endl;
    cout << "Уровень: " << lvl << endl;
    cout << "Броня: " << armor << endl;
}

void NPC::Create() {}

bool NPC::CanLevelUp() const
{
    return lvl < std::numeric_limits<short>::max();
}

void NPC::LvlUp(GameEvents* events)
{
    if (!CanLevelUp())
        return;
    ++lvl;

    Recalculate();

    if (events)
        events->NotifyLvlUp(name, lvl);
}

void NPC::Recalculate()
{
    damage += LevelBonus(lvl);
    health += LevelBonus(lvl);
    armor += LevelBonus(lvl);
}

void NPC::Save(std::ostream& out) const
{
    out << std::quoted(name) << '\n'
        << lvl << '\n'
        << health << '\n'
        << damage << '\n'
        << armor << '\n'
        << static_cast<int>(equipmentQuality) << '\n'
        << isEnemy << '\n';
}

bool NPC::Load(std::istream& in)
{
    int quality = 0;
    if (!(in >> std::quoted(name) >> lvl) || !ReadUnsigned(in, health) || !ReadUnsigned(in, damage) ||
        !ReadUnsigned(in, armor) || !(in >> quality >> isEnemy))
        return false;
    if (lvl < 1 || quality < 0 || quality > 4)
        return false;
    equipmentQuality = static_cast<WeaponQuality>(quality);
    return true;
}

void takeDamage(NPC& npc, unsigned int damage)
{
    if (npc.health == 0)
        return;

    unsigned int received = damage < npc.health ? damage : npc.health;
    npc.health -= received;
    cout << "Вы получили " << received << " единиц урона" << endl;
    cout << "Текущее здоровье = " << npc.health << endl;

    if (npc.health == 0)
        npc.SayDeath();
}

bool NPC::operator==(const NPC& other) const
{
    return lvl == other.lvl;
}

bool NPC::operator!=(const NPC& other) const
{
    return !(*this == other);
}

bool NPC::operator<(const NPC& other) const
{
    return this->lvl < other.lvl;
}

bool NPC::operator>(const NPC& other) const
{
    return other < *this;
}

bool NPC::operator<=(const NPC& other) const
{
    return !(other < *this);
}

bool NPC::operator>=(const NPC& other) const
{
    return !(*this < other);
}
