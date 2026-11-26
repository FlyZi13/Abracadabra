#ifndef ABRACADABRA_CHARACTERFACTORY_H
#define ABRACADABRA_CHARACTERFACTORY_H

#include "NPC.h"
#include <memory>
#include <string>

std::unique_ptr<NPC> CreateCharacter(int classIndex, const std::string& name);

#endif
