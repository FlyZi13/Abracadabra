#include "NPC.h"
#include <iostream>

using namespace std;

NPC::~NPC() = default;

void NPC::SayDeath() {
    cout << name << " погибает\n";
}

unsigned int NPC::GetDamage()   // геттер
{
    return damage;
}

unsigned int NPC::GetHealth() { return health; }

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

void NPC::LvlUp() {
    lvl += 1;
    cout << name << " повысил уровень персонажа\n";
    Recalculate();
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

