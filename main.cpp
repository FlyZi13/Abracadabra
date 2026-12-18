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
    (void)ImGui::SFML::UpdateFontTexture();

    Player player;
    GameEvents gameEvents;
    GameLog gameLog;
    GameStatistics gameStatistics;
    gameEvents.Subscribe(gameLog);
    gameEvents.Subscribe(gameStatistics);

    GameState currentState = GameState::MainMenu;
    int selectedClass = 0;
    const char* classes[] = {"Воин", "Волшебник", "Паладин"};
    int selectedQuality = 0;
    const char* qualities[] = {"Обычное", "Необычное", "Редкое", "Эпическое", "Легендарное"};
    char heroName[64] = "Герой";
    sf::Clock clock;
    std::string statusMessage;
    std::string comparisonMessage;
    int comparisonClass = 0;
    int comparisonLevel = 1;
    char weaponName[64] = "Меч";
    int weaponDamage = 5;
    char spellName[64] = "Огненный шар";
    int spellDamage = 8;

    while (window.isOpen() && currentState != GameState::Exit)
    {
        while (const auto event = window.pollEvent())
        {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>()) currentState = GameState::Exit;
        }
        if (currentState == GameState::Exit) break;

        ImGui::SFML::Update(window, clock.restart());

        switch (currentState)
        {
        case GameState::MainMenu:
            ImGui::Begin("Главное меню");
            ImGui::Text("Абракадабра");
            ImGui::Separator();
            if (const NPC* hero = player.PeekCharacter())
            {
                std::string heroLine = "Текущий герой: ";
                heroLine += hero->GetName();
                heroLine += " (";
                heroLine += hero->GetClassName();
                heroLine += ")";
                ImGui::TextUnformatted(heroLine.c_str());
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
            if (ImGui::Button("Выход")) currentState = GameState::Exit;
            ImGui::End();
            break;

        case GameState::CharacterCreation:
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
            if (ImGui::Button("Назад")) currentState = GameState::MainMenu;
            ImGui::End();
            break;

        case GameState::Story:
            ImGui::Begin("История");
            ImGui::TextWrapped("Королевству угрожают существа из древнего леса.");
            ImGui::TextWrapped("Создай героя, улучши экипировку и приготовься к путешествию.");
            if (player.PeekCharacter())
                ImGui::Text("Твой герой готов отправиться в путь.");
            else
                ImGui::Text("Сначала создай персонажа.");
            if (ImGui::Button("Назад")) currentState = GameState::MainMenu;
            ImGui::End();
            break;

        case GameState::CharacterInfo:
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
                {
                    if (ImGui::CollapsingHeader("Оружие"))
                    {
                        ImGui::InputText("Название оружия", weaponName, sizeof(weaponName));
                        ImGui::InputInt("Урон оружия", &weaponDamage);
                        if (ImGui::Button("Добавить оружие") && weaponDamage >= 0)
                            warrior->AddWeapon(weaponName, static_cast<unsigned int>(weaponDamage));
                        ImGui::SameLine();
                        if (ImGui::Button("Сортировать оружие"))
                            warrior->SortWeapons();
                        const Weapon* bestWeapon = nullptr;
                        for (const Weapon& weapon : warrior->GetWeapons())
                        {
                            ImGui::TextUnformatted((weapon.name + " — урон " + std::to_string(weapon.damage)).c_str());
                            if (!bestWeapon || weapon > *bestWeapon)
                                bestWeapon = &weapon;
                        }
                        if (bestWeapon)
                            ImGui::TextUnformatted((std::string("Самое сильное: ") + bestWeapon->name + " (" + std::to_string(bestWeapon->damage) + ")").c_str());
                    }
                }

                if (auto* wizard = dynamic_cast<Wizard*>(hero))
                {
                    if (ImGui::CollapsingHeader("Заклинания"))
                    {
                        ImGui::InputText("Название заклинания", spellName, sizeof(spellName));
                        ImGui::InputInt("Урон заклинания", &spellDamage);
                        if (ImGui::Button("Добавить заклинание") && spellDamage >= 0)
                            wizard->AddSpell(spellName, static_cast<unsigned int>(spellDamage));
                        ImGui::SameLine();
                        if (ImGui::Button("Сортировать заклинания"))
                            wizard->SortSpells();
                        const Spell* bestSpell = nullptr;
                        for (const Spell& spell : wizard->GetSpells())
                        {
                            ImGui::TextUnformatted((spell.name + " — урон " + std::to_string(spell.damage)).c_str());
                            if (!bestSpell || spell > *bestSpell)
                                bestSpell = &spell;
                        }
                        if (bestSpell)
                            ImGui::TextUnformatted((std::string("Самое сильное: ") + bestSpell->name + " (" + std::to_string(bestSpell->damage) + ")").c_str());
                    }
                }

                ImGui::Separator();
                ImGui::TextUnformatted("Сравнение уровней");
                ImGui::Combo("Класс соперника", &comparisonClass, classes, 3);
                ImGui::SliderInt("Уровень соперника", &comparisonLevel, 1, 50);
                if (ImGui::Button("Сравнить") )
                {
                    auto opponent = CreateCharacter(comparisonClass, "Соперник");
                    for (int level = 1; opponent && level < comparisonLevel; ++level)
                        opponent->LvlUp();
                    if (opponent && *hero > *opponent)
                        comparisonMessage = "Твой герой выше уровнем.";
                    else if (opponent && *hero < *opponent)
                        comparisonMessage = "Соперник выше уровнем.";
                    else if (opponent && *hero == *opponent)
                        comparisonMessage = "Уровни одинаковые.";
                }
                if (!comparisonMessage.empty())
                    ImGui::TextUnformatted(comparisonMessage.c_str());

                if (ImGui::Button("Повысить уровень"))
                    hero->LvlUp(&gameEvents);
                ImGui::TextUnformatted((std::string("Повышений уровня за игру: ") + std::to_string(gameStatistics.GetLvlUps())).c_str());
            }
            else
                ImGui::Text("Сначала создайте персонажа!");
            if (ImGui::Button("Назад")) currentState = GameState::MainMenu;
            ImGui::End();
            break;

        case GameState::Exit:
            break;
        }

        window.clear(sf::Color(30, 30, 40));
        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();
    return 0;
}
