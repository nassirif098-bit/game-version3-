#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

enum class EnemyState { Patrol, Chase, Dead };

class Enemy {
public:
    // Constructeur avec position de départ optionnelle
    Enemy(sf::Texture& texture, sf::Vector2f startPos = {600.f, 480.f});

    void update(float dt, sf::Vector2f playerPos);
    void draw(sf::RenderWindow& window);
    void reset();

    void kill();
    bool isAlive() const;

    sf::Vector2f  getPosition() const;
    sf::FloatRect getBounds()   const;

    // Public pour que Level puisse configurer les points de patrouille
    void setPatrolPoints(std::vector<sf::Vector2f> points);

private:
    sf::Sprite  sprite;
    EnemyState  state = EnemyState::Patrol;

    sf::Vector2f              startPosition;
    std::vector<sf::Vector2f> patrolPoints;
    int   currentPoint   = 0;

    float patrolSpeed    = 80.f;
    float chaseSpeed     = 150.f;
    float detectionRange = 250.f;

    float deathTimer    = 0.f;
    float deathDuration = 0.5f;

    void patrol(float dt);
    void chase(float dt, sf::Vector2f playerPos);
};
