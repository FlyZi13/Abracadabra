#include "Circle.hpp"

Circle::Circle() {
    shape.setOrigin({42.0f, 42.0f});
    shape.setPosition({610.0f, 295.0f});
    shape.setFillColor(sf::Color(90, 170, 235));
    shape.setOutlineColor(sf::Color::White);
    shape.setOutlineThickness(2.0f);
}

void Circle::SetPosition(float x, float y) { shape.setPosition({x, y}); }
void Circle::SetRadius(float radius) {
    shape.setRadius(radius);
    shape.setOrigin({radius, radius});
}
void Circle::SetColor(const sf::Color& color) { shape.setFillColor(color); shape.setOutlineColor(color); }
void Circle::SetVisible(bool value) { visible = value; }
void Circle::SetFilled(bool value) { filled = value; }
sf::Vector2f Circle::GetPosition() const { return shape.getPosition(); }
float Circle::GetRadius() const { return shape.getRadius(); }
bool Circle::IsVisible() const { return visible; }
bool Circle::IsFilled() const { return filled; }

void Circle::Draw(sf::RenderTarget& target) const {
    if (!visible) return;
    auto copy = shape;
    if (!filled) copy.setFillColor(sf::Color::Transparent);
    target.draw(copy);
}
