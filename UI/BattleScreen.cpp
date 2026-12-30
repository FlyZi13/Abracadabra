#include "UI/Screens.h"
#include "Player/Player.h"
#include <imgui.h>
#include "Game/Battle.h"

void ShowBattle(NPC& hero, Battle& battle, GameState& state, GameEvents& events)
{
    ImGui::SetNextWindowSize({540, 0}, ImGuiCond_Always);
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, {0.5f, 0.5f});
    ImGui::Begin("Древний лес", nullptr, ImGuiWindowFlags_NoCollapse);
    ImGui::Text("%s  /  %s  /  Уровень %d", hero.GetName(), hero.GetClassName(), hero.GetLevel());
    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, ImVec4(0.18f, 0.64f, 0.44f, 1));
    ImGui::ProgressBar(float(hero.GetHealth()) / battle.heroMax, {-1, 18}, "");
    ImGui::Text("Здоровье героя: %u / %u", hero.GetHealth(), battle.heroMax);
    ImGui::Spacing();
    ImGui::Text("%s: %u / %u", battle.enemy.GetName(), battle.enemy.GetHealth(), battle.enemyMax);
    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, ImVec4(0.82f, 0.32f, 0.24f, 1));
    ImGui::ProgressBar(float(battle.enemy.GetHealth()) / battle.enemyMax, {-1, 18}, "");
    ImGui::PopStyleColor(2);
    ImGui::Separator();
    ImGui::TextWrapped("%s", battle.message.c_str());

    bool active = hero.GetHealth() && battle.enemy.GetHealth();
    if (active)
    {
        ImGui::Text("Ход %d. Страж атакует на %u.", battle.turn, battle.IncomingDamage(hero));
        if (battle.turn % 3 == 0)
            ImGui::TextColored({1, 0.74f, 0.3f, 1}, "Страж замахнулся для двойного удара!");
        if (ImGui::Button("Атаковать"))
            battle.Play(Action::Attack, hero, events);
        ImGui::SameLine();
        if (ImGui::Button("Блок и контрудар"))
            battle.Play(Action::Block, hero, events);
        ImGui::Text("Атака: %u. Блок: половина урона, в ответ получишь 1.", hero.GetDamage());

        const char* skill = "Удар щитом (+15 к урону, без ответа)";
        if (hero.GetCharacterClass() == CharacterClass::Wizard)
            skill = "Огненный шар (двойной урон)";
        if (hero.GetCharacterClass() == CharacterClass::Paladin)
            skill = "Исцеление (до +15 здоровья)";
        ImGui::BeginDisabled(battle.specialUsed || (hero.GetCharacterClass() == CharacterClass::Paladin &&
                                                    hero.GetHealth() >= battle.heroMax));
        if (ImGui::Button(skill))
            battle.Play(Action::Special, hero, events);
        ImGui::EndDisabled();
        ImGui::TextDisabled(battle.specialUsed ? "Приём использован" : "Один раз за бой");
    }
    ImGui::Separator();
    if (ImGui::Button(active ? "Отступить" : "Вернуться в лагерь"))
        state = GameState::MainMenu;
    ImGui::End();
}
