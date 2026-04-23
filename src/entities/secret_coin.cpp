#include "SecretCollectible.hpp"
#include <cmath>

// ============================================================
//  SecretCollectible Implementation
// ============================================================

SecretCollectible::SecretCollectible(const sf::Texture& texture, sf::Vector2f position)
    : m_sprite(texture), m_baseY(position.y) {
    
    // Center the origin for rotation effects
    m_sprite.setOrigin({texture.getSize().x / 2.f, texture.getSize().y / 2.f});
    
    // Set initial position
    m_sprite.setPosition(position);
    
    // Scale to fit game resolution
    m_sprite.setScale({0.25f, 0.25f});
    
    // Make it glow with special color tint
    m_sprite.setColor({255, 200, 100, 255});
}

void SecretCollectible::update(float dt, float scrollSpeed) {
    if (m_collected) return;
    
    // Scroll with background (moves from right to left)
    m_sprite.move({-scrollSpeed * dt, 0.f});
    
    // Floating animation - up and down motion
    m_floatTimer += dt;
    float currentX = m_sprite.getPosition().x;
    float newY = m_baseY + std::sin(m_floatTimer * 3.f) * 12.f;
    m_sprite.setPosition({currentX, newY});
    
    // Rotation animation for extra flair
    m_sprite.rotate(sf::degrees(180.f * dt));
}

void SecretCollectible::draw(sf::RenderWindow& window) {
    if (!m_collected) {
        window.draw(m_sprite);
    }
}

sf::FloatRect SecretCollectible::getBounds() const {
    return m_sprite.getGlobalBounds();
}

sf::Vector2f SecretCollectible::getPosition() const {
    return m_sprite.getPosition();
}

bool SecretCollectible::isOffScreen() const {
    return m_sprite.getPosition().x + m_sprite.getGlobalBounds().size.x < 0.f;
}

void SecretCollectible::collect() {
    m_collected = true;
}