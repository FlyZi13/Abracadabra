#include "UI/Screens.h"
#include "Player/Player.h"
#include <imgui.h>
#include "Characters/CharacterFactory.h"
#include "Characters/Warrior.h"
#include "Characters/Wizard.h"
#include "Game/Events/GameStatistics.h"

static void ShowWeapons(Warrior& warrior)
{
    static char weaponName[64] = "Меч";
    static int weaponDamage = 5;

    if (ImGui::CollapsingHeader("Оружие"))
    {
        ImGui::InputText("Название оружия", weaponName, sizeof(weaponName));
        ImGui::InputInt("Урон оружия", &weaponDamage);
        if (ImGui::Button("Добавить оружие") && weaponDamage >= 0)
            warrior.AddWeapon(weaponName, static_cast<unsigned int>(weaponDamage));
        ImGui::SameLine();
        if (ImGui::Button("Сортировать оружие"))
            warrior.SortWeapons();
        const Weapon* bestWeapon = nullptr;
        for (const Weapon& weapon : warrior.GetWeapons())
        {
            ImGui::TextUnformatted((weapon.name + " — урон " + std::to_string(weapon.damage)).c_str());
            if (!bestWeapon || weapon > *bestWeapon)
                bestWeapon = &weapon;
        }
        if (bestWeapon)
            ImGui::TextUnformatted((std::string("Самое сильное: ") + bestWeapon->name + " (" +
                                    std::to_string(bestWeapon->damage) + ")")
                                       .c_str());
    }
}

static void ShowSpells(Wizard& wizard)
{
    static char spellName[64] = "Огненный шар";
    static int spellDamage = 8;

    if (ImGui::CollapsingHeader("Заклинания"))
    {
        ImGui::InputText("Название заклинания", spellName, sizeof(spellName));
        ImGui::InputInt("Урон заклинания", &spellDamage);
        if (ImGui::Button("Добавить заклинание") && spellDamage >= 0)
            wizard.AddSpell(spellName, static_cast<unsigned int>(spellDamage));
        ImGui::SameLine();
        if (ImGui::Button("Сортировать заклинания"))
            wizard.SortSpells();
        const Spell* bestSpell = nullptr;
        for (const Spell& spell : wizard.GetSpells())
        {
            ImGui::TextUnformatted((spell.name + " — урон " + std::to_string(spell.damage)).c_str());
            if (!bestSpell || spell > *bestSpell)
                bestSpell = &spell;
        }
        if (bestSpell)
            ImGui::TextUnformatted(
                (std::string("Самое сильное: ") + bestSpell->name + " (" + std::to_string(bestSpell->damage) + ")")
                    .c_str());
    }
}

static void ShowLevelComparison(const NPC& hero)
{
    static std::string comparisonMessage;
    static int comparisonClass = 0;
    static int comparisonLevel = 1;

    ImGui::Separator();
    ImGui::TextUnformatted("Сравнение уровней");
    ImGui::Combo("Класс соперника", &comparisonClass, classNames, IM_ARRAYSIZE(classNames));
    ImGui::SliderInt("Уровень соперника", &comparisonLevel, 1, 50);
    if (ImGui::Button("Сравнить"))
    {
        auto opponent = CreateCharacter(comparisonClass, "Соперник");
        for (int level = 1; opponent && level < comparisonLevel; ++level)
            opponent->LvlUp();
        if (opponent && hero > *opponent)
            comparisonMessage = "Твой герой выше уровнем.";
        else if (opponent && hero < *opponent)
            comparisonMessage = "Соперник выше уровнем.";
        else if (opponent && hero == *opponent)
            comparisonMessage = "Уровни одинаковые.";
    }
    if (!comparisonMessage.empty())
        ImGui::TextUnformatted(comparisonMessage.c_str());
}

void ShowHeroInfo(Player& player, GameState& currentState, GameEvents& gameEvents,
                  const GameStatistics& gameStatistics)
{
    ImGui::Begin("Информация о персонаже");
    if (NPC* hero = player.PeekCharacter())
    {
        ImGui::TextUnformatted((std::string("Имя: ") + hero->GetName()).c_str());
        ImGui::TextUnformatted((std::string("Класс: ") + hero->GetClassName()).c_str());
        ImGui::TextUnformatted((std::string("Уровень: ") + std::to_string(hero->GetLevel())).c_str());
        ImGui::TextUnformatted((std::string("Здоровье: ") + std::to_string(hero->GetHealth())).c_str());
        ImGui::TextUnformatted((std::string("Урон: ") + std::to_string(hero->GetDamage())).c_str());
        ImGui::TextUnformatted((std::string("Броня: ") + std::to_string(hero->GetArmor())).c_str());
        ImGui::TextUnformatted(
            (std::string("Качество снаряжения: ") + QualityName(hero->GetEquipmentQuality())).c_str());
        if (const auto* warrior = dynamic_cast<const Warrior*>(hero))
            ImGui::TextUnformatted((std::string("Сила: ") + std::to_string(warrior->GetStrength())).c_str());
        if (const auto* wizard = dynamic_cast<const Wizard*>(hero))
            ImGui::TextUnformatted((std::string("Интеллект: ") + std::to_string(wizard->GetIntellect())).c_str());

        if (auto* warrior = dynamic_cast<Warrior*>(hero))
            ShowWeapons(*warrior);

        if (auto* wizard = dynamic_cast<Wizard*>(hero))
            ShowSpells(*wizard);

        ShowLevelComparison(*hero);

        if (hero->CanLevelUp() && ImGui::Button("Повысить уровень"))
            hero->LvlUp(&gameEvents);
        ImGui::TextUnformatted(
            (std::string("Повышений уровня за игру: ") + std::to_string(gameStatistics.GetLvlUps())).c_str());
    }
    else
        ImGui::Text("Сначала создайте персонажа!");
    if (ImGui::Button("Назад"))
        currentState = GameState::MainMenu;
    ImGui::End();
}
