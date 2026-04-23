#pragma once
#include <SFML/Graphics.hpp>

class Coin {
public:
    Coin(const sf::Texture& texture, sf::Vector2f position);

    void update(float dt, float scrollSpeed);
    void draw(sf::RenderWindow& window) const;

    sf::FloatRect getBounds()           const;
    bool          isOffScreen()         const;
    bool          isCollected()         const; // true quand animation de collecte terminée
    bool          isReadyForRemoval()   const; // ✅ même condition — utilisé pour erase dans le vecteur
    void          collect();                   // déclenche la collecte

private:
    sf::Sprite m_sprite;
    float      m_floatTimer      = 0.f;
    float      m_baseY           = 0.f;
    float      m_floatAmpl       = 5.f;
    float      m_floatSpeed      = 3.f;
    bool       m_collected       = false;
    float      m_collectTimer    = 0.f;
    float      m_collectDuration = 0.3f;
};
