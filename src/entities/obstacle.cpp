#include "Obstacle.hpp"

Obstacle::Obstacle(float x, float y, float w, float h, bool visible) {
    shape.setPosition({x, y});
    shape.setSize({w, h});

    if (visible) {
        shape.setFillColor(sf::Color(80, 80, 80));
        shape.setOutlineThickness(1.5f);
        shape.setOutlineColor(sf::Color(120, 120, 120));
    } else {
        shape.setFillColor(sf::Color::Transparent);
        shape.setOutlineThickness(0.f);
    }
}
void Obstacle::draw(sf::RenderWindow& window) { window.draw(shape); }
sf::FloatRect Obstacle::getBounds() const { return shape.getGlobalBounds(); }