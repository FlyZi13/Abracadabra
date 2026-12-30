#pragma once

#include "Characters/NPC.h"
#include "Characters/CharacterClass.h"
#include <memory>
#include <string>

std::unique_ptr<NPC> CreateCharacter(CharacterClass characterClass, const std::string& name);
std::unique_ptr<NPC> CreateCharacter(int classIndex, const std::string& name);
