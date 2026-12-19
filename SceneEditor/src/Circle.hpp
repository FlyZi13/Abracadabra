#pragma once

#include <SFML/Graphics.hpp>

class Circle {
private:
    sf::CircleShape shape{42.0f};
    bool visible{true};
    bool filled{true};

public:
    Circle();
    void SetPosition(float x, float y);
    void SetRadius(float radius);
    void SetColor(const sf::Color& color);
    void SetVisible(bool value);
    void SetFilled(bool value);
    sf::Vector2f GetPosition() const;
    float GetRadius() const;
    bool IsVisible() const;
    bool IsFilled() const;
    void Draw(sf::RenderTarget& target) const;
};
