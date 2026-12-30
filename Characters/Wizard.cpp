#include "Characters/Wizard.h"
#include <iostream>
#include "Game/SaveData.h"
#include <utility>
#include <iomanip>
#include <istream>
#include <ostream>
#include <cstddef>
#include <algorithm>

using namespace std;

Wizard::Wizard()
{
    damage = 27;
    baseHealth = 21;
    health = baseHealth;
    armor = 10;
}

Wizard::Wizard(string name, unsigned int level) : Wizard()
{
    this->name = std::move(name);
    for (unsigned int i = 1; i < level; ++i)
        LvlUp();
}

void Wizard::Create()
{
    cout << "Вы создали Мага\nЗадайте имя игрока: ";
    cin >> name;

    GetInfo();
    LearnSpell();
}

void Wizard::GetInfo()
{
    NPC::GetInfo();
    cout << "Интеллект: " << intellect << endl;
}

void Wizard::LearnSpell()
{
    Spell spell;
    spell.damage = 1;
    spell.name = "Вспышка";
    spells.push_back(spell);

    cout << name << " Изучил заклинение " << spells[0].name << endl;
    cout << "Добавка к урона = " << spells[0].damage << endl;
}

void Wizard::AddSpell(const std::string& spellName, unsigned int spellDamage)
{
    Spell spell;
    spell.name = spellName;
    spell.damage = spellDamage;
    spells.push_back(std::move(spell));
}

const std::vector<Spell>& Wizard::GetSpells() const
{
    return spells;
}

short Wizard::GetIntellect() const
{
    return intellect;
}

void Wizard::SortSpells()
{
    std::sort(spells.begin(), spells.end());
}

void Wizard::Recalculate()
{
    damage += (1 + lvl * intellect * 0.1);
    health += (1 + lvl * intellect * 0.1);
    armor += (1 + lvl * intellect * 0.1);
}

Wizard::~Wizard() {}

void Wizard::SayDeath()
{
    cout << name << " испускает дух\n";
}

const char* Wizard::GetClassName() const
{
    return "Волшебник";
}

void Wizard::SetEquipmentQuality(WeaponQuality quality)
{
    if (spells.empty())
        LearnSpell();
    spells.front().quality = quality;
    NPC::SetEquipmentQuality(quality);
}

CharacterClass Wizard::GetCharacterClass() const
{
    return CharacterClass::Wizard;
}

void Wizard::SaveWizard(std::ostream& out) const
{
    out << intellect << '\n' << spells.size() << '\n';
    for (const Spell& spell : spells)
    {
        out << std::quoted(spell.name) << ' ' << spell.damage << ' ' << static_cast<int>(spell.quality) << '\n';
    }
}

bool Wizard::LoadWizard(std::istream& in)
{
    std::size_t count = 0;
    if (!(in >> intellect >> count) || count > 1000)
        return false;

    spells.clear();
    for (std::size_t i = 0; i < count; ++i)
    {
        Spell spell;
        int quality = 0;
        if (!(in >> std::quoted(spell.name)) || !ReadUnsigned(in, spell.damage) ||
            !(in >> quality) || quality < 0 || quality > 4)
            return false;
        spell.quality = static_cast<WeaponQuality>(quality);
        spells.push_back(std::move(spell));
    }
    return true;
}

void Wizard::Save(std::ostream& out) const
{
    NPC::Save(out);
    SaveWizard(out);
}

bool Wizard::Load(std::istream& in)
{
    return NPC::Load(in) && LoadWizard(in);
}
