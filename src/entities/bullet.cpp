#include "Bullet.hpp"

Bullet::Bullet() {
    shape.setSize({10.f, 5.f});
    shape.setFillColor(sf::Color::Yellow);
    shape.setOutlineThickness(1.f);
    shape.setOutlineColor(sf::Color(255, 220, 0));
}

void Bullet::shoot(sf::Vector2f from, sf::Vector2f dir) {
    shape.setPosition(from);
    direction = dir;
    active    = true;
}

// Utilise dt pour un mouvement frame-rate indépendant
void Bullet::update(float dt) {
    if (!active) return;

    shape.move(direction * speed * dt);

    // Désactive si hors écran
    auto pos = shape.getPosition();
    if (pos.x > 900.f || pos.x < -20.f ||
        pos.y > 700.f || pos.y < -20.f)
        active = false;
}

void Bullet::draw(sf::RenderWindow& window) {
    if (active) window.draw(shape);
}

bool          Bullet::isActive()  const { return active; }
sf::FloatRect Bullet::getBounds() const { return shape.getGlobalBounds(); }
void          Bullet::deactivate()      { active = false; }
