#include "Characters/CharacterFactory.h"
#include "Game/Battle.h"
#include "Game/Events/GameStatistics.h"
#include "Player/Player.h"
#include <cstdio>
#include <fstream>
#include <iostream>
#include <limits>

static int errors = 0;

static void Check(bool passed, const char* message)
{
    if (!passed)
    {
        std::cerr << message << '\n';
        ++errors;
    }
}

int main()
{
    const char* path = "abracadabra-test-save.tmp";
    Player player;
    Check(!player.Save(path), "Сохранение без героя");

    for (int type = 0; type < 3; ++type)
    {
        player.Create(CreateCharacter(type, "Герой теста"));
        NPC& hero = *player.PeekCharacter();
        const auto damage = hero.GetDamage();
        hero.SetEquipmentQuality(WeaponQuality::Rare);
        hero.SetEquipmentQuality(WeaponQuality::Rare);
        Check(hero.GetDamage() == damage + QualityBonus(WeaponQuality::Rare), "Бонус начислен дважды");
        hero.SetEquipmentQuality(WeaponQuality::Common);
        Check(hero.GetDamage() == damage, "Старый бонус остался после смены качества");

        GameEvents events;
        GameStatistics stats;
        events.Subscribe(stats);
        Battle battle;
        battle.Start(hero);
        if (type == 2)
        {
            battle.Play(Action::Special, hero, events);
            Check(!battle.specialUsed && battle.turn == 1, "Лечение при полном здоровье тратит ход");
        }
        hero.TakeDamage(2);
        battle.Play(Action::Special, hero, events);
        const auto turn = battle.turn;
        battle.Play(Action::Special, hero, events);
        Check(battle.turn == turn, "Повторный спецприём");
        battle.enemy.SetHealth(1);
        battle.Play(Action::Attack, hero, events);
        battle.Play(Action::Attack, hero, events);
        Check(stats.GetLvlUps() == 1 && hero.GetLevel() == 2, "Награда за победу");

        const auto hp = hero.GetHealth();
        Check(player.Save(path) && player.Load(path), "Ошибка сохранения или загрузки");
        NPC* loaded = player.PeekCharacter();
        Check(loaded->GetHealth() == hp && static_cast<int>(loaded->GetCharacterClass()) == type, "Данные героя");
        std::ofstream(path) << "ABRACADABRA_SAVE_V1\n0\n\"Test\"\n1\n-1\n20\n15\n0\n1\n21\n0\n";
        Check(!player.Load(path) && player.PeekCharacter() == loaded, "Загружено отрицательное здоровье");
    }
    std::ofstream(path) << "ABRACADABRA_SAVE_V1\n0\n\"Test\"\n" << std::numeric_limits<short>::max()
                        << "\n30\n20\n15\n0\n1\n21\n0\n";
    Check(player.Load(path), "Загрузка максимального уровня");
    player.PeekCharacter()->LvlUp();
    Check(player.PeekCharacter()->GetLevel() > 0, "Переполнение уровня");
    std::remove(path);
    player.GetCharacter();
    player.GetInfo();
    return errors ? 1 : 0;
}
