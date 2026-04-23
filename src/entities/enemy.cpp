#include "Enemy.hpp"
#include "../utils/Math.hpp"
#include <cmath>

// Constructeur mis à jour avec startPos
Enemy::Enemy(sf::Texture& texture, sf::Vector2f startPos)
    : sprite(texture),
      startPosition(startPos)
{
    sprite.setPosition(startPos);
    sprite.setTextureRect(sf::IntRect({0, 2 * 64}, {64, 64}));
    sprite.setScale({1.5f, 1.5f});

    // Points de patrouille par défaut autour de la position de départ
    patrolPoints.push_back({startPos.x - 100.f, startPos.y});
    patrolPoints.push_back({startPos.x + 100.f, startPos.y});
}

void Enemy::setPatrolPoints(std::vector<sf::Vector2f> points) {
    patrolPoints = std::move(points);
    currentPoint = 0;
}

void Enemy::update(float dt, sf::Vector2f playerPos) {
    if (state == EnemyState::Dead) {
        deathTimer += dt;
        sprite.rotate(sf::degrees(360.f * dt));
        sprite.move({0.f, 200.f * dt});
        float alpha = 255.f * (1.f - deathTimer / deathDuration);
        if (alpha < 0.f) alpha = 0.f;
        sprite.setColor({255, 255, 255, static_cast<uint8_t>(alpha)});
        return;
    }

    float dx = playerPos.x - sprite.getPosition().x;
    float dy = playerPos.y - sprite.getPosition().y;
    float dist = std::sqrt(dx*dx + dy*dy);

    state = (dist < detectionRange) ? EnemyState::Chase : EnemyState::Patrol;

    if (state == EnemyState::Patrol) patrol(dt);
    else                             chase(dt, playerPos);
}

void Enemy::patrol(float dt) {
    if (patrolPoints.empty()) return;
    sf::Vector2f target = patrolPoints[currentPoint];
    sf::Vector2f diff   = target - sprite.getPosition();
    float dist = std::sqrt(diff.x*diff.x + diff.y*diff.y);
    if (dist < 5.f) {
        currentPoint = (currentPoint + 1) % (int)patrolPoints.size();
        return;
    }
    auto dir = normalizedVector(diff);
    sprite.move(dir * patrolSpeed * dt);
    sprite.setScale({(dir.x < 0.f ? -1.5f : 1.5f), 1.5f});
}

void Enemy::chase(float dt, sf::Vector2f playerPos) {
    sf::Vector2f diff = playerPos - sprite.getPosition();
    auto dir = normalizedVector(diff);
    sprite.move(dir * chaseSpeed * dt);
    sprite.setScale({(dir.x < 0.f ? -1.5f : 1.5f), 1.5f});
}

void Enemy::draw(sf::RenderWindow& window) {
    if (state == EnemyState::Dead && deathTimer >= deathDuration) return;
    window.draw(sprite);
}

void Enemy::kill() {
    if (state != EnemyState::Dead) {
        state      = EnemyState::Dead;
        deathTimer = 0.f;
    }
}

bool Enemy::isAlive() const {
    return !(state == EnemyState::Dead && deathTimer >= deathDuration);
}

void Enemy::reset() {
    sprite.setPosition(startPosition);
    sprite.setColor({255, 255, 255, 255});
    sprite.setRotation(sf::degrees(0.f));
    sprite.setScale({1.5f, 1.5f});
    state        = EnemyState::Patrol;
    currentPoint = 0;
    deathTimer   = 0.f;
}

sf::Vector2f  Enemy::getPosition() const { return sprite.getPosition(); }
sf::FloatRect Enemy::getBounds()   const { return sprite.getGlobalBounds(); }
