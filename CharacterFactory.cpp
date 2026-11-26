#include "CharacterFactory.h"
#include "Paladin.h"
#include "Warrior.h"
#include "Wizard.h"

std::unique_ptr<NPC> CreateCharacter(int classIndex, const std::string& name)
{
    switch (classIndex)
    {
    case 0: return std::make_unique<Warrior>(name);
    case 1: return std::make_unique<Wizard>(name);
    case 2:
    {
        auto paladin = std::make_unique<Paladin>(name);
        return paladin;
    }
    default: return nullptr;
    }
}
