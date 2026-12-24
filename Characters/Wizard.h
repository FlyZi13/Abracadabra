#ifndef ABRACADABRA_WIZARD_H
#define ABRACADABRA_WIZARD_H

#include "Characters/NPC.h"
#include "Items/Spell.h"
#include <string>
#include <iosfwd>
#include <vector>

using namespace std;

class Wizard : virtual public NPC {
protected:
    short intellect {29};
    vector<Spell> spells;

public:
    Wizard();
    Wizard(string name, unsigned int level = 1);

    void Create() override;
    void GetInfo() override;
    void SayDeath() override;
    const char* GetClassName() const override;
    void SetEquipmentQuality(WeaponQuality quality) override;
    void LearnSpell();
    void AddSpell(const std::string& name, unsigned int damage);
    const std::vector<Spell>& GetSpells() const;
    short GetIntellect() const;
    void SortSpells();
    void Recalculate();

    ~Wizard() override;

    CharacterClass GetCharacterClass() const override;
    void Save(std::ostream& out) const override;
    bool Load(std::istream& in) override;

protected:
    void SaveWizard(std::ostream& out) const;
    bool LoadWizard(std::istream& in);
};

#endif //ABRACADABRA_WIZARD_H
