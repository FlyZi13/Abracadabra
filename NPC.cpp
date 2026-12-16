#include "NPC.h"
#include <iostream>

#include "GameEvents.h"

using namespace std;

NPC::~NPC() = default;

void NPC::SayDeath() {
    cout << name << " погибает\n";
}

const char* NPC::GetClassName() const {
    return "NPC";
}

const char* NPC::GetName() const {
    return name.c_str();
}

void NPC::SetEquipmentQuality(WeaponQuality quality) {
    equipmentQuality = quality;
    damage += QualityBonus(quality);
}

WeaponQuality NPC::GetEquipmentQuality() const {
    return equipmentQuality;
}

unsigned int NPC::GetDamage() const   // геттер
{
    return damage;
}

unsigned int NPC::GetHealth() const { return health; }

short NPC::GetLevel() const { return lvl; }

unsigned int NPC::GetArmor() const { return armor; }

void NPC::SetHealth(unsigned int health)   // сеттер
{
    this->health = health;
}

void NPC::GetInfo() {
    cout << "Имя: " << name << endl;
    cout << "Здоровье: " << health << endl;
    cout << "Урон: " << damage << endl;
    cout << "Уровень: " << lvl << endl;
    cout << "Броня: " << armor << endl;
}

void NPC::Create()   // создать нпс нельзя поэтому он виртуальный и весь класс тоже
{
}


//интерфейс - программный контракт определяющий операции,
//доступные компонентам программы

void NPC::LvlUp(GameEvents& events) {
    lvl += 1;
    // cout << name << " повысил уровень персонажа\n";
    Recalculate();

    events.NotifyLvlUp(name, lvl);
}



void NPC::Recalculate()   // кастомизировать для война и волшебника зависимости от интеллекта/силы
{
    damage += (1 + lvl * 0.1);
    health += (1 + lvl * 0.1);
    armor += (1 + lvl * 0.1);
}

// можно использовать даже private поля класса NPC, так как функция TakeDamage является дружественной к классу NPC
// (Нарушает инкапсуляцию, но иногда это необходимо)
void takeDamage(unique_ptr<NPC> npc, unsigned int damage) {
    npc->health -= damage;
    cout << "Вы получили " << damage << " единиц урона" << endl;
    cout << "Текущее здоровье = " << npc->health << endl;
    npc->SayDeath();
}

bool NPC::operator<(const NPC &other) const {
    return this->lvl< other.lvl;
}

bool NPC::operator>(const NPC &other) const {
    return other < *this;
}

bool NPC::operator<=(const NPC &other) const {
    return !(other < *this);
}

bool NPC::operator>=(const NPC &other) const {
    return other < *this;
}
