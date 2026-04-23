#pragma once
#include <SFML/Graphics.hpp>

class ObstacleRunner {
public:
    // Le constructeur ne prend plus que la texture et les coordonnées
    ObstacleRunner(sf::Texture& texture, float x, float y);

    void update(float dt);
    void draw(sf::RenderWindow& window);

    bool isOffScreen() const;
    sf::FloatRect getBounds() const;

private:
    sf::Sprite sprite;
    float speed = 250.f;
};