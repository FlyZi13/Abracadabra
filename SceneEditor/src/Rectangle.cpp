#include "Rectangle.hpp"

Rectangle::Rectangle() {
    shape.setOrigin({55.0f, 40.0f});
    shape.setPosition({610.0f, 420.0f});
    shape.setFillColor(sf::Color(230, 160, 70));
    shape.setOutlineColor(sf::Color::White);
    shape.setOutlineThickness(2.0f);
}

void Rectangle::SetPosition(float x, float y) { shape.setPosition({x, y}); }
void Rectangle::SetSize(float width, float height) {
    shape.setSize({width, height});
    shape.setOrigin({width / 2.0f, height / 2.0f});
}
void Rectangle::SetColor(const sf::Color& color) { shape.setFillColor(color); shape.setOutlineColor(color); }
void Rectangle::SetVisible(bool value) { visible = value; }
void Rectangle::SetFilled(bool value) { filled = value; }
sf::Vector2f Rectangle::GetPosition() const { return shape.getPosition(); }
sf::Vector2f Rectangle::GetSize() const { return shape.getSize(); }
bool Rectangle::IsVisible() const { return visible; }
bool Rectangle::IsFilled() const { return filled; }

void Rectangle::Draw(sf::RenderTarget& target) const {
    if (!visible) return;
    auto copy = shape;
    if (!filled) copy.setFillColor(sf::Color::Transparent);
    target.draw(copy);
}
