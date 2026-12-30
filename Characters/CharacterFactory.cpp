#include "Characters/CharacterFactory.h"
#include "Characters/Paladin.h"
#include "Characters/Warrior.h"
#include "Characters/Wizard.h"

std::unique_ptr<NPC> CreateCharacter(CharacterClass characterClass, const std::string& name)
{
    switch (characterClass)
    {
    case CharacterClass::Warrior:
        return std::make_unique<Warrior>(name);
    case CharacterClass::Wizard:
        return std::make_unique<Wizard>(name);
    case CharacterClass::Paladin:
        return std::make_unique<Paladin>(name);
    }
    return nullptr;
}

std::unique_ptr<NPC> CreateCharacter(int classIndex, const std::string& name)
{
    if (classIndex < 0 || classIndex > 2)
        return nullptr;
    return CreateCharacter(static_cast<CharacterClass>(classIndex), name);
}
