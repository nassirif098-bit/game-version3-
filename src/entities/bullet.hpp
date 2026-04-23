#pragma once
#include <SFML/Graphics.hpp>

// ============================================================
//  Bullet — projectile tiré par le joueur
// ============================================================
class Bullet {
public:
    Bullet();

    // Lance le projectile depuis `from` dans la direction `dir`
    void shoot(sf::Vector2f from, sf::Vector2f direction);
    void update(float dt);         // dt = delta-time en secondes
    void draw(sf::RenderWindow& window);

    bool          isActive()  const;
    sf::FloatRect getBounds() const;
    void          deactivate();

private:
    sf::RectangleShape shape;
    sf::Vector2f       direction;
    float              speed  = 400.f;
    bool               active = false;
};
