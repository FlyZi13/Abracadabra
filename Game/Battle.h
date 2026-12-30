#pragma once

#include "Characters/Evil.h"
#include "Game/Events/GameEvents.h"

#include <string>

enum class Action
{
    Attack,
    Block,
    Special
};

struct Battle
{
    Evil enemy{"Лесной страж", 8, 85};
    unsigned int enemyMax = 85;
    unsigned int heroMax = 0;
    int turn = 1;
    bool specialUsed = false;
    std::string message;

    void Start(const NPC& hero);
    unsigned int IncomingDamage(const NPC& hero) const;
    void Play(Action action, NPC& hero, GameEvents& events);
};
