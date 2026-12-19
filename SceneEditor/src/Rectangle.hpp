#pragma once

#include <SFML/Graphics.hpp>

class Rectangle {
private:
    sf::RectangleShape shape{{110.0f, 80.0f}};
    bool visible{true};
    bool filled{true};

public:
    Rectangle();
    void SetPosition(float x, float y);
    void SetSize(float width, float height);
    void SetColor(const sf::Color& color);
    void SetVisible(bool value);
    void SetFilled(bool value);
    sf::Vector2f GetPosition() const;
    sf::Vector2f GetSize() const;
    bool IsVisible() const;
    bool IsFilled() const;
    void Draw(sf::RenderTarget& target) const;
};
