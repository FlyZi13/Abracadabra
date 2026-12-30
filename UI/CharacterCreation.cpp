#include "UI/Screens.h"
#include "Player/Player.h"
#include <imgui.h>
#include "Characters/CharacterFactory.h"
#include <utility>

void CreateHero(Player& player, GameState& currentState)
{
    static int selectedClass = 0;
    static int selectedQuality = 0;
    static char heroName[64] = "Герой";

    ImGui::Begin("Создание персонажа");
    ImGui::InputText("Имя", heroName, sizeof(heroName));
    ImGui::Combo("Класс", &selectedClass, classNames, IM_ARRAYSIZE(classNames));
    ImGui::Combo("Качество снаряжения", &selectedQuality, qualityNames, IM_ARRAYSIZE(qualityNames));
    if (ImGui::Button("Создать"))
    {
        auto newHero = CreateCharacter(selectedClass, heroName);
        if (newHero)
        {
            newHero->SetEquipmentQuality(static_cast<WeaponQuality>(selectedQuality));
            player.Create(std::move(newHero));
            currentState = GameState::MainMenu;
        }
    }
    if (ImGui::Button("Назад"))
        currentState = player.PeekCharacter() ? GameState::MainMenu : GameState::Title;
    ImGui::End();
}
