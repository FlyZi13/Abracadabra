#pragma once

#include "Characters/NPC.h"
#include <string>

using namespace std;

class Evil : public NPC
{
public:
    Evil();
    explicit Evil(string name);
    Evil(string name, unsigned int damage);
    Evil(string name, unsigned int damage, unsigned int health);
    Evil(string name, unsigned int damage, unsigned int health, unsigned int armor);

    ~Evil() override;
};
