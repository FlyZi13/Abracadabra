#include "UI/Screens.h"
#include "Player/Player.h"
#include <imgui.h>
#include <algorithm>
#include <cmath>

static bool TitleButton(const char* label, ImU32 color, ImU32 hover, float scale, bool primary = false)
{
    ImGui::PushStyleColor(ImGuiCol_Button, color);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, hover);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, color);
    ImGui::PushStyleColor(ImGuiCol_Text, primary ? IM_COL32(35, 14, 25, 255) : IM_COL32(255, 241, 218, 255));
    bool clicked = ImGui::Button(label, {-1, 56 * scale});
    ImGui::PopStyleColor(4);
    return clicked;
}

void ShowTitleScreen(Player& player, GameState& state, ImFont* titleFont, ImFont* buttonFont)
{
    static bool loadError = false;
    const ImVec2 size = ImGui::GetIO().DisplaySize;
    const float scale = std::min(size.x / 1000.f, size.y / 700.f);
    if (scale <= 0)
        return;

    const float x = size.x / 2;
    const float y = size.y / 2;
    const ImU32 gold = IM_COL32(255, 213, 122, 255);
    auto* art = ImGui::GetBackgroundDrawList();
    const char* title = "АБРАКАДАБРА";
    float fontSize = 74 * scale;
    float width = titleFont->CalcTextSizeA(fontSize, FLT_MAX, 0, title).x;
    ImVec2 pos(x - width / 2, y - 224 * scale);
    art->AddText(titleFont, fontSize, {pos.x + 2, pos.y + 4}, IM_COL32(19, 8, 32, 235), title);
    art->AddText(titleFont, fontSize, pos, gold, title);

    float top = y - 242 * scale;
    art->AddLine({x - 176 * scale, top}, {x + 176 * scale, top}, gold, 2 * scale);
    for (int i = 0; i < 8; ++i)
    {
        float angle = i * 0.785398f;
        float radius = (i % 2 ? 15 : 25) * scale;
        art->AddTriangleFilled({x - 4 * scale * std::sin(angle), top + 4 * scale * std::cos(angle)},
                               {x + 4 * scale * std::sin(angle), top - 4 * scale * std::cos(angle)},
                               {x + radius * std::cos(angle), top + radius * std::sin(angle)}, gold);
    }

    ImGui::SetNextWindowPos({x, y + 34 * scale}, ImGuiCond_Always, {0.5f, 0.5f});
    ImGui::SetNextWindowSize({400 * scale, 268 * scale});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {25 * scale, 35 * scale});
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {0, 15 * scale});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 20 * scale);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 2 * scale);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10 * scale);
    ImGui::PushStyleColor(ImGuiCol_WindowBg, IM_COL32(32, 11, 40, 249));
    ImGui::PushStyleColor(ImGuiCol_Border, gold);
    ImGui::Begin("##TitleScreen", nullptr,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
    ImGui::PushFont(buttonFont);
    ImGui::SetWindowFontScale(scale);
    if (TitleButton("Новая игра", IM_COL32(247, 181, 65, 255), IM_COL32(255, 211, 110, 255), scale, true))
    {
        loadError = false;
        state = GameState::CharacterCreation;
    }
    if (TitleButton("Загрузить игру", IM_COL32(87, 43, 86, 255), IM_COL32(127, 69, 122, 255), scale))
    {
        loadError = !player.Load("save.txt");
        if (!loadError)
            state = GameState::MainMenu;
    }
    if (TitleButton("Выход", IM_COL32(128, 40, 55, 255), IM_COL32(175, 58, 72, 255), scale))
        state = GameState::Exit;
    ImGui::PopFont();
    ImGui::End();
    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar(5);

    if (loadError)
    {
        const char* error = "Сохранение не найдено или повреждено";
        float w = ImGui::CalcTextSize(error).x;
        float line = y + 185 * scale;
        art->AddRectFilled({x - w / 2 - 12, line - 6}, {x + w / 2 + 12, line + 24}, IM_COL32(32, 11, 40, 245), 6);
        art->AddText({x - w / 2, line}, gold, error);
    }
}
