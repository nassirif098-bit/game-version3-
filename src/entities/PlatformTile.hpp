#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class PlatformTile {
public:
    PlatformTile(float x, float y, float width, float height, 
                 sf::Color color = sf::Color(100, 80, 60));
    
    void draw(sf::RenderWindow& window);
    sf::FloatRect getBounds() const;
    sf::Vector2f getPosition() const;
    float getWidth() const;
    float getHeight() const;
    
    void setPosition(float x, float y);
    void move(float dx, float dy);

private:
    sf::RectangleShape shape;
    sf::Color color;
};

class PlatformManager {
public:
    PlatformManager();
    
    // Génère un niveau de plateformes
    void generateLevel(int levelNumber);
    
    // Met à jour le défilement des plateformes
    void update(float dt, float scrollSpeed);
    
    // Dessine toutes les plateformes
    void draw(sf::RenderWindow& window);
    
    // Getters
    const std::vector<PlatformTile>& getPlatforms() const { return platforms; }
    std::vector<PlatformTile>& getPlatformsMutable() { return platforms; }
    
    // Collision
    bool checkCollision(const sf::FloatRect& playerBounds, sf::Vector2f& correction);
    bool isOnGround(const sf::FloatRect& playerBounds, float& groundY);
    
    // Reset
    void reset();

private:
    std::vector<PlatformTile> platforms;
    float worldOffset = 0.f;
    
    void addPlatform(float x, float y, float width, float height, 
                     sf::Color color = sf::Color(100, 80, 60));
    void clear();
};