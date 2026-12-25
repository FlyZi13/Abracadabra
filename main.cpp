#include <algorithm>
#include <cmath>
#include <filesystem>
#include "Game/Battle.h"
#include "Characters/NPC.h"
#include "Characters/CharacterFactory.h"
#include "Game/GameEvents.h"
#include "Game/GameLog.h"
#include "Game/GameStatistics.h"
#include "Game/GameState.h"
#include "Player/Player.h"
#include "Characters/Warrior.h"
#include "Characters/Wizard.h"
#include "Items/Weapon.h"
#include "Items/WeaponQuality.h"
#include <SFML/Graphics.hpp>
#include <imgui-SFML.h>
#include <imgui.h>
#include <iostream>
#include <memory>
#include <string>


const char* QualityName(WeaponQuality quality)
{
    switch (quality)
    {
    case WeaponQuality::Common: return "Обычное";
    case WeaponQuality::Uncommon: return "Необычное";
    case WeaponQuality::Rare: return "Редкое";
    case WeaponQuality::Epic: return "Эпическое";
    case WeaponQuality::Legendary: return "Легендарное";
    }
    return "Неизвестно";
}

const char* const classes[] = {"Воин", "Волшебник", "Паладин"};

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
        if (ImGui::Button("Атаковать")) battle.Play(Action::Attack, hero, events);
        ImGui::SameLine();
        if (ImGui::Button("Блок и контрудар")) battle.Play(Action::Block, hero, events);
        ImGui::Text("Атака: %u. Блок: половина урона, в ответ получишь 1.", hero.GetDamage());

        const char* skill = "Удар щитом (+15 к урону, без ответа)";
        if (hero.GetCharacterClass() == CharacterClass::Wizard)
            skill = "Огненный шар (двойной урон)";
        if (hero.GetCharacterClass() == CharacterClass::Paladin)
            skill = "Исцеление (до +15 здоровья)";
        ImGui::BeginDisabled(battle.specialUsed ||
            (hero.GetCharacterClass() == CharacterClass::Paladin && hero.GetHealth() >= battle.heroMax));
        if (ImGui::Button(skill)) battle.Play(Action::Special, hero, events);
        ImGui::EndDisabled();
        ImGui::TextDisabled(battle.specialUsed ? "Приём использован" : "Один раз за бой");
    }
    ImGui::Separator();
    if (ImGui::Button(active ? "Отступить" : "Вернуться в лагерь"))
        state = GameState::MainMenu;
    ImGui::End();
}

bool TitleButton(const char* label, ImU32 color, ImU32 hover, float scale, bool primary = false)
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
    if (scale <= 0) return;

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
    ImGui::Begin("##TitleScreen", nullptr, ImGuiWindowFlags_NoDecoration |
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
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
        if (!loadError) state = GameState::MainMenu;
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
        unsigned int maxHealth = Battle::MaxHealth(*hero);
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
    if (ImGui::Button("Создать персонажа")) currentState = GameState::CharacterCreation;
    if (ImGui::Button("История")) currentState = GameState::Story;
    if (ImGui::Button("Информация о персонаже")) currentState = GameState::CharacterInfo;
    if (ImGui::Button("Сохранить персонажа"))
        statusMessage = player.Save("save.txt") ? "Персонаж сохранён." : "Не удалось сохранить: сначала создайте персонажа";
    if (ImGui::Button("Загрузить персонажа"))
        statusMessage = player.Load("save.txt") ? "Персонаж загружен" : "Не удалось загрузить: файл отсутствует или повреждён";
    if (!statusMessage.empty()) ImGui::TextUnformatted(statusMessage.c_str());
    if (ImGui::Button("На главный экран")) currentState = GameState::Title;
    if (ImGui::Button("Выход")) currentState = GameState::Exit;
    ImGui::End();
}

void CreateHero(Player& player, GameState& currentState)
{
    static int selectedClass = 0;
    static int selectedQuality = 0;
    static const char* const qualities[] = {"Обычное", "Необычное", "Редкое", "Эпическое", "Легендарное"};
    static char heroName[64] = "Герой";

    ImGui::Begin("Создание персонажа");
    ImGui::InputText("Имя", heroName, sizeof(heroName));
    ImGui::Combo("Класс", &selectedClass, classes, 3);
    ImGui::Combo("Качество снаряжения", &selectedQuality, qualities, 5);
    if (ImGui::Button("Создать"))
    {
        std::unique_ptr<NPC> newHero;
        newHero = CreateCharacter(selectedClass, heroName);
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

void ShowStory(Player& player, GameState& currentState)
{
    ImGui::Begin("История");
    ImGui::TextWrapped("Королевству угрожают существа из древнего леса.");
    ImGui::TextWrapped("Создай героя, улучши экипировку и приготовься к путешествию.");
    if (player.PeekCharacter())
        ImGui::Text("Твой герой готов отправиться в путь.");
    else
        ImGui::Text("Сначала создай персонажа.");
    if (ImGui::Button("Назад")) currentState = GameState::MainMenu;
    ImGui::End();
}

void ShowWeapons(Warrior& warrior)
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
            ImGui::TextUnformatted((std::string("Самое сильное: ") + bestWeapon->name + " (" + std::to_string(bestWeapon->damage) + ")").c_str());
    }
}

void ShowSpells(Wizard& wizard)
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
            ImGui::TextUnformatted((std::string("Самое сильное: ") + bestSpell->name + " (" + std::to_string(bestSpell->damage) + ")").c_str());
    }
}

void ShowLevelComparison(const NPC& hero)
{
    static std::string comparisonMessage;
    static int comparisonClass = 0;
    static int comparisonLevel = 1;

    ImGui::Separator();
    ImGui::TextUnformatted("Сравнение уровней");
    ImGui::Combo("Класс соперника", &comparisonClass, classes, 3);
    ImGui::SliderInt("Уровень соперника", &comparisonLevel, 1, 50);
    if (ImGui::Button("Сравнить") )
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

void ShowHeroInfo(Player& player, GameState& currentState, GameEvents& gameEvents, const GameStatistics& gameStatistics)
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
        ImGui::TextUnformatted((std::string("Качество снаряжения: ") + QualityName(hero->GetEquipmentQuality())).c_str());
        if (const auto* warrior = dynamic_cast<const Warrior*>(hero))
            ImGui::TextUnformatted((std::string("Сила: ") + std::to_string(warrior->GetStrength())).c_str());
        if (const auto* wizard = dynamic_cast<const Wizard*>(hero))
            ImGui::TextUnformatted((std::string("Интеллект: ") + std::to_string(wizard->GetIntellect())).c_str());

        if (auto* warrior = dynamic_cast<Warrior*>(hero))
            ShowWeapons(*warrior);

        if (auto* wizard = dynamic_cast<Wizard*>(hero))
            ShowSpells(*wizard);

        ShowLevelComparison(*hero);

        if (ImGui::Button("Повысить уровень"))
            hero->LvlUp(&gameEvents);
        ImGui::TextUnformatted((std::string("Повышений уровня за игру: ") + std::to_string(gameStatistics.GetLvlUps())).c_str());
    }
    else
        ImGui::Text("Сначала создайте персонажа!");
    if (ImGui::Button("Назад")) currentState = GameState::MainMenu;
    ImGui::End();
}

int main()
{
    // GameLog log;
    // GameStatistics statistics;
    // IGameeEventListener& listener = log;
    // listener.OnLvlUp("Arthur", 2);
    //
    // vector<IGameeEventListener*> listeners;
    // listeners.push_back(&log);
    // listeners.push_back(&statistics);
    //
    // for (IGameeEventListener* listener : listeners)
    //     listener->OnLvlUp("Gena", 3);
    //
    // statistics.Show();




    // Weapon sword, axe;
    // sword.name = "меч"; axe.name = "топор";
    // sword.damage = 25; axe.damage = 25;
    // sword.quality = WeaponQuality::Common; axe.quality = WeaponQuality::Common;
    //
    // if (sword == axe)
    //     std::cout << "Одинаковое оружие" << std::endl;
    // else
    //     std::cout << "Разное оружие" << std::endl;
    //
    // if (axe > sword)
    //     std::cout << "Одинаковое оружие" << std::endl;
    // else
    //     std::cout << "Разное оружие" << std::endl;
    //
    // if (sword > axe)
    //     std::cout << "топор лучше чем меч" << std::endl;
    // else
    //     std::cout << "меч лучше чем топор" << std::endl;
    //





    sf::RenderWindow window(sf::VideoMode({1000, 700}), sf::String(U"Абракадабра"));
    window.setFramerateLimit(60);
    if (!ImGui::SFML::Init(window)) return 1;

    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->Clear();
    io.Fonts->AddFontFromFileTTF(
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        18.0f,
        nullptr,
        io.Fonts->GetGlyphRangesCyrillic());
    const char* georgia = "/System/Library/Fonts/Supplemental/Georgia.ttf";
    ImFont* titleFont = io.Fonts->AddFontFromFileTTF(georgia, 74, nullptr, io.Fonts->GetGlyphRangesCyrillic());
    ImFont* buttonFont = io.Fonts->AddFontFromFileTTF(georgia, 32, nullptr, io.Fonts->GetGlyphRangesCyrillic());
    (void)ImGui::SFML::UpdateFontTexture();

    sf::Texture landscape;
    auto backgroundPath = std::filesystem::path(__FILE__).parent_path() / "assets" / "forest.png";
    bool hasBackground = landscape.loadFromFile(backgroundPath);

    Player player;
    Battle battle;
    GameEvents gameEvents;
    GameLog gameLog;
    GameStatistics gameStatistics;
    gameEvents.Subscribe(gameLog);
    gameEvents.Subscribe(gameStatistics);

    GameState currentState = GameState::Title;
    sf::Clock clock;

    while (window.isOpen() && currentState != GameState::Exit)
    {
        while (const auto event = window.pollEvent())
        {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>()) currentState = GameState::Exit;
        }
        if (currentState == GameState::Exit) break;

        ImGui::SFML::Update(window, clock.restart());

        window.clear(sf::Color(30, 30, 40));
        if (currentState == GameState::Title && hasBackground)
        {
            sf::Sprite background(landscape);
            sf::Vector2f screen(window.getSize());
            sf::Vector2f image(landscape.getSize());
            float scale = std::max(screen.x / image.x, screen.y / image.y);
            background.setScale({scale, scale});
            background.setPosition((screen - image * scale) / 2.f);
            if (screen.x > 0 && screen.y > 0)
            {
                window.setView(sf::View(screen / 2.f, screen));
                window.draw(background);
            }
        }

        switch (currentState)
        {
        case GameState::Title:
            ShowTitleScreen(player, currentState, titleFont, buttonFont);
            break;

        case GameState::MainMenu:
            ShowMainMenu(player, currentState, battle);
            break;

        case GameState::Battle:
            ShowBattle(*player.PeekCharacter(), battle, currentState, gameEvents);
            break;

        case GameState::CharacterCreation:
            CreateHero(player, currentState);
            break;

        case GameState::Story:
            ShowStory(player, currentState);
            break;

        case GameState::CharacterInfo:
            ShowHeroInfo(player, currentState, gameEvents, gameStatistics);
            break;

        case GameState::Exit:
            break;
        }

        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();
    return 0;
}
