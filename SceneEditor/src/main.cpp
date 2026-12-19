#include "Circle.hpp"
#include "Rectangle.hpp"
#include <SFML/Graphics.hpp>
#include <imgui-SFML.h>
#include <imgui.h>
#include <cstdint>
#include <string>

int main() {
    sf::RenderWindow window(sf::VideoMode({960, 600}), sf::String(U"Редактор сцены Абракадабра"));
    window.setFramerateLimit(60);
    if (!ImGui::SFML::Init(window)) return 1;

    Circle circle;
    Rectangle rectangle;
    sf::Clock clock;
    int selectedObject = 0;
    int changes = 0;
    float color[3] = {0.35f, 0.67f, 0.92f};

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>()) window.close();
            if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (click->button == sf::Mouse::Button::Left && click->position.x >= 320) {
                    if (selectedObject == 0)
                        circle.SetPosition(static_cast<float>(click->position.x), static_cast<float>(click->position.y));
                    else
                        rectangle.SetPosition(static_cast<float>(click->position.x), static_cast<float>(click->position.y));
                    ++changes;
                }
            }
        }

        ImGui::SFML::Update(window, clock.restart());
        ImGui::SetNextWindowPos({10.0f, 10.0f}, ImGuiCond_Always);
        ImGui::SetNextWindowSize({290.0f, 580.0f}, ImGuiCond_Always);
        ImGui::Begin("Редактор сцены");
        ImGui::TextUnformatted("Фигура");
        ImGui::RadioButton("Круг", &selectedObject, 0);
        ImGui::SameLine();
        ImGui::RadioButton("Прямоугольник", &selectedObject, 1);

        sf::Vector2f position = selectedObject == 0 ? circle.GetPosition() : rectangle.GetPosition();
        float x = position.x;
        float y = position.y;
        if (ImGui::SliderFloat("Положение по X", &x, 330.0f, 940.0f)) {
            selectedObject == 0 ? circle.SetPosition(x, y) : rectangle.SetPosition(x, y);
            ++changes;
        }
        if (ImGui::SliderFloat("Положение по Y", &y, 30.0f, 570.0f)) {
            selectedObject == 0 ? circle.SetPosition(x, y) : rectangle.SetPosition(x, y);
            ++changes;
        }

        bool visible = selectedObject == 0 ? circle.IsVisible() : rectangle.IsVisible();
        if (ImGui::Checkbox("Показывать фигуру", &visible)) {
            selectedObject == 0 ? circle.SetVisible(visible) : rectangle.SetVisible(visible);
            ++changes;
        }
        bool filled = selectedObject == 0 ? circle.IsFilled() : rectangle.IsFilled();
        if (ImGui::Checkbox("Заливка", &filled)) {
            selectedObject == 0 ? circle.SetFilled(filled) : rectangle.SetFilled(filled);
            ++changes;
        }

        if (selectedObject == 0) {
            float radius = circle.GetRadius();
            if (ImGui::SliderFloat("Радиус", &radius, 10.0f, 100.0f)) {
                circle.SetRadius(radius);
                ++changes;
            }
        } else {
            sf::Vector2f size = rectangle.GetSize();
            float width = size.x;
            float height = size.y;
            if (ImGui::SliderFloat("Ширина", &width, 20.0f, 240.0f)) {
                rectangle.SetSize(width, height);
                ++changes;
            }
            if (ImGui::SliderFloat("Высота", &height, 20.0f, 200.0f)) {
                rectangle.SetSize(width, height);
                ++changes;
            }
        }

        if (ImGui::ColorEdit3("Цвет", color)) {
            const sf::Color selectedColor(static_cast<std::uint8_t>(color[0] * 255),
                                          static_cast<std::uint8_t>(color[1] * 255),
                                          static_cast<std::uint8_t>(color[2] * 255));
            selectedObject == 0 ? circle.SetColor(selectedColor) : rectangle.SetColor(selectedColor);
            ++changes;
        }

        ImGui::Separator();
        ImGui::TextUnformatted((std::string("Изменений: ") + std::to_string(changes)).c_str());
        ImGui::TextWrapped("Щёлкните справа, чтобы переместить выбранную фигуру.");
        ImGui::End();

        window.clear(sf::Color(38, 42, 52));
        sf::RectangleShape scene({630.0f, 580.0f});
        scene.setPosition({320.0f, 10.0f});
        scene.setFillColor(sf::Color(27, 30, 38));
        window.draw(scene);
        circle.Draw(window);
        rectangle.Draw(window);
        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();
    return 0;
}
