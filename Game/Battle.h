#pragma once

#include "Characters/Evil.h"
#include "Game/GameEvents.h"
#include <algorithm>
#include <string>

enum class Action { Attack, Block, Special };

struct Battle {
    Evil enemy{"Лесной страж", 8, 85};
    unsigned int enemyMax = 85;
    unsigned int heroMax = 0;
    int turn = 1;
    bool specialUsed = false;
    std::string message;

    // Здоровье нового героя плюс прибавки за каждый полученный уровень.
    static unsigned int MaxHealth(const NPC& hero) {
        unsigned int hp = 25;
        if (hero.GetCharacterClass() == CharacterClass::Warrior) hp = 30;
        if (hero.GetCharacterClass() == CharacterClass::Wizard) hp = 21;
        for (int level = 2; level <= hero.GetLevel(); ++level)
            hp += 1 + level / 10;
        return std::max(hp, hero.GetHealth());
    }

    void Start(const NPC& hero) {
        heroMax = MaxHealth(hero);
        enemyMax = 85 + 3 * (hero.GetLevel() - 1);
        enemy.SetHealth(enemyMax);
        turn = 1;
        specialUsed = false;
        message = "Страж преградил дорогу. Твой ход!";
    }

    unsigned int IncomingDamage(const NPC& hero) const {
        unsigned int hit = enemy.GetDamage() + (hero.GetLevel() - 1) / 3;
        if (turn % 3 == 0) hit *= 2;
        return hit - std::min(hit - 1, hero.GetArmor() / 5);
    }

    void Play(Action action, NPC& hero, GameEvents& events) {
        if (!hero.GetHealth() || !enemy.GetHealth()) return;

        unsigned int hit = hero.GetDamage();
        unsigned int reply = IncomingDamage(hero);
        if (action == Action::Block) {
            hit /= 2;
            reply = 1;
        }
        if (action == Action::Special) {
            if (specialUsed) return;
            specialUsed = true;
            switch (hero.GetCharacterClass()) {
            case CharacterClass::Warrior:
                hit += 15;
                reply = 0;
                break;
            case CharacterClass::Wizard:
                hit *= 2;
                break;
            case CharacterClass::Paladin:
                hero.SetHealth(std::min(heroMax, hero.GetHealth() + 15));
                hit = 0;
                break;
            }
        }

        hit = std::min(hit, enemy.GetHealth());
        if (hit) takeDamage(enemy, hit);
        if (!enemy.GetHealth()) {
            hero.LvlUp(&events);
            heroMax = MaxHealth(hero);
            message = "Победа! Страж повержен. Награда — новый уровень.";
            return;
        }

        reply = std::min(reply, hero.GetHealth());
        if (reply) takeDamage(hero, reply);
        message = hit ? "Твой удар: " + std::to_string(hit) : "Исцеление";
        message += ". Ответ стража: " + std::to_string(reply) + ".";
        if (!hero.GetHealth()) message = "Поражение. Вернись в лагерь и отдохни.";
        ++turn;
    }
};
