#include "UI/Screens.h"
#include "Player/Player.h"
#include <imgui.h>

void ShowStory(Player& player, GameState& currentState)
{
    ImGui::Begin("История");
    ImGui::TextWrapped("Королевству угрожают существа из древнего леса.");
    ImGui::TextWrapped("Создай героя, улучши экипировку и приготовься к путешествию.");
    if (player.PeekCharacter())
        ImGui::Text("Твой герой готов отправиться в путь.");
    else
        ImGui::Text("Сначала создай персонажа.");
    if (ImGui::Button("Назад"))
        currentState = GameState::MainMenu;
    ImGui::End();
}
