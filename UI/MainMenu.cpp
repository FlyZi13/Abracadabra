#include "UI/Screens.h"
#include "Player/Player.h"
#include <imgui.h>
#include "Game/Battle.h"

void ShowMainMenu(Player& player, GameState& currentState, Battle& battle)
{
    static std::string statusMessage;

    ImGui::Begin("Главное меню");
    ImGui::Text("Абракадабра");
    ImGui::Separator();
    if (NPC* hero = player.PeekCharacter())
    {
        std::string heroLine = "Текущий герой: ";
        heroLine += hero->GetName();
        heroLine += " (";
        heroLine += hero->GetClassName();
        heroLine += ")";
        ImGui::TextUnformatted(heroLine.c_str());
        unsigned int maxHealth = hero->GetMaxHealth();
        ImGui::Text("Здоровье: %u / %u", hero->GetHealth(), maxHealth);
        if (hero->GetHealth() && ImGui::Button("Войти в древний лес"))
        {
            battle.Start(*hero);
            currentState = GameState::Battle;
            statusMessage.clear();
        }
        if (hero->GetHealth() < maxHealth && ImGui::Button("Отдохнуть в лагере"))
        {
            hero->SetHealth(maxHealth);
            statusMessage = "Здоровье восстановлено.";
        }
        ImGui::Separator();
    }
    else
        ImGui::Text("Герой не выбран");
    if (ImGui::Button("Создать персонажа"))
        currentState = GameState::CharacterCreation;
    if (ImGui::Button("История"))
        currentState = GameState::Story;
    if (ImGui::Button("Информация о персонаже"))
        currentState = GameState::CharacterInfo;
    if (ImGui::Button("Сохранить персонажа"))
        statusMessage =
            player.Save("save.txt") ? "Персонаж сохранён." : "Не удалось сохранить: сначала создайте персонажа";
    if (ImGui::Button("Загрузить персонажа"))
        statusMessage =
            player.Load("save.txt") ? "Персонаж загружен" : "Не удалось загрузить: файл отсутствует или повреждён";
    if (!statusMessage.empty())
        ImGui::TextUnformatted(statusMessage.c_str());
    if (ImGui::Button("На главный экран"))
        currentState = GameState::Title;
    if (ImGui::Button("Выход"))
        currentState = GameState::Exit;
    ImGui::End();
}
