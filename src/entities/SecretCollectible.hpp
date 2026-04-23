#pragma once
#include <SFML/Graphics.hpp>

// ============================================================
//  Secret Collectible - Hidden items for secret ending
// ============================================================
class SecretCollectible {
public:
    SecretCollectible(const sf::Texture& texture, sf::Vector2f position);
    
    void update(float dt, float scrollSpeed);
    void draw(sf::RenderWindow& window);
    
    sf::FloatRect getBounds() const;
    sf::Vector2f getPosition() const;
    bool isOffScreen() const;
    bool isCollected() const { return m_collected; }
    bool isReadyForRemoval() const { return m_collected; }
    
    void collect();
    
private:
    sf::Sprite m_sprite;
    bool m_collected = false;
    float m_floatTimer = 0.f;
    float m_baseY = 0.f;
};