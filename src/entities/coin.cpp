// ============================================================
// FILE: Coin.cpp  —  fix isReadyForRemoval() scope
// ============================================================
#include "Coin.hpp"
#include <cmath>

Coin::Coin(const sf::Texture& texture, sf::Vector2f position)
    : m_sprite(texture),
      m_floatTimer(0.f),
      m_baseY(position.y)
{
    m_sprite.setOrigin({texture.getSize().x / 2.f, texture.getSize().y / 2.f});
    m_sprite.setPosition(position);
    m_sprite.setScale({0.25f, 0.25f});
}

void Coin::update(float dt, float scrollSpeed) {
    if (m_collected) {
        m_collectTimer += dt;
        m_sprite.setScale({0.35f, 0.35f});
        int alpha = static_cast<int>(255 * (1.f - m_collectTimer / m_collectDuration));
        if (alpha < 0) alpha = 0;
        auto c = m_sprite.getColor();
        m_sprite.setColor({c.r, c.g, c.b, static_cast<uint8_t>(alpha)});
        return;
    }

    m_sprite.move({-scrollSpeed * dt, 0.f});

    m_floatTimer += dt;
    float newY = m_baseY + std::sin(m_floatTimer * m_floatSpeed) * m_floatAmpl;
    m_sprite.setPosition({m_sprite.getPosition().x, newY});
}

void Coin::draw(sf::RenderWindow& window) const {
    window.draw(m_sprite);
}

sf::FloatRect Coin::getBounds() const { return m_sprite.getGlobalBounds(); }

bool Coin::isOffScreen() const {
    return m_sprite.getPosition().x + m_sprite.getGlobalBounds().size.x < 0.f;
}

bool Coin::isCollected() const {
    return m_collected && m_collectTimer >= m_collectDuration;
}

// ✅ Fix: ajout du scope Coin:: — sans ça le compilateur le traite
//    comme une fonction libre et ne trouve pas les membres m_collected etc.
bool Coin::isReadyForRemoval() const {
    return m_collected && m_collectTimer >= m_collectDuration;
}

void Coin::collect() {
    if (!m_collected) {
        m_collected    = true;
        m_collectTimer = 0.f;
    }
}
