#include "Game/Battle.h"
#include <algorithm>

void Battle::Start(const NPC& hero)
{
    heroMax = hero.GetMaxHealth();
    enemyMax = 85 + 3 * (hero.GetLevel() - 1);
    enemy.SetHealth(enemyMax);
    turn = 1;
    specialUsed = false;
    message = "Страж преградил дорогу. Твой ход!";
}

unsigned int Battle::IncomingDamage(const NPC& hero) const
{
    unsigned int hit = enemy.GetDamage() + (hero.GetLevel() - 1) / 3;
    if (turn % 3 == 0)
        hit *= 2;
    return hit - std::min(hit - 1, hero.GetArmor() / 5);
}

void Battle::Play(Action action, NPC& hero, GameEvents& events)
{
    if (!hero.GetHealth() || !enemy.GetHealth())
        return;

    unsigned int hit = hero.GetDamage();
    unsigned int reply = IncomingDamage(hero);
    if (action == Action::Block)
    {
        hit /= 2;
        reply = 1;
    }
    if (action == Action::Special)
    {
        if (specialUsed || (hero.GetCharacterClass() == CharacterClass::Paladin && hero.GetHealth() >= heroMax))
            return;
        specialUsed = true;
        switch (hero.GetCharacterClass())
        {
        case CharacterClass::Warrior:
            hit += 15;
            reply = 0;
            break;
        case CharacterClass::Wizard:
            hit *= 2;
            break;
        case CharacterClass::Paladin:
            hero.Heal(15);
            hit = 0;
            break;
        }
    }

    hit = std::min(hit, enemy.GetHealth());
    if (hit)
        enemy.TakeDamage(hit);
    if (!enemy.GetHealth())
    {
        if (!hero.CanLevelUp())
        {
            message = "Победа! Страж повержен. Достигнут максимальный уровень.";
            return;
        }
        hero.LvlUp(&events);
        heroMax = hero.GetMaxHealth();
        message = "Победа! Страж повержен. Награда — новый уровень.";
        return;
    }

    reply = std::min(reply, hero.GetHealth());
    if (reply)
        hero.TakeDamage(reply);
    message = hit ? "Твой удар: " + std::to_string(hit) : "Исцеление";
    message += ". Ответ стража: " + std::to_string(reply) + ".";
    if (!hero.GetHealth())
        message = "Поражение. Вернись в лагерь и отдохни.";
    ++turn;
}
