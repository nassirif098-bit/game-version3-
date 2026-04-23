#pragma once
#include <SFML/Graphics.hpp>

class Obstacle {
public:
    Obstacle(float x, float y, float w, float h, bool visible = true);
    void draw(sf::RenderWindow& window);
    sf::FloatRect getBounds() const;

private:
    sf::RectangleShape shape;
    
};