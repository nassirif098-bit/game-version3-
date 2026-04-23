#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "../utils/SoundManager.hpp"

// ============================================================
//  Player — personnage principal contrôlé par le joueur
// ============================================================
enum class PlayerState { Alive, Hurt, Dead };

class Obstacle;     // Forward declaration
class PlatformTile; // Forward declaration

class Player {
public:
    Player(sf::Texture& run1, sf::Texture& run2, SoundManager& sounds);

    // Gère input clavier, physique, animation et sons
    void handleInput(float dt, const std::vector<PlatformTile>& platforms);
    void handleInput(float dt, const std::vector<Obstacle>& obstacles); // Legacy
    void draw(sf::RenderWindow& window);
    void reset();

    // Appelée quand l'ennemi ou un obstacle touche le joueur
    void takeHit();

    // Getters
    sf::Vector2f  getPosition() const;
    sf::FloatRect getBounds()   const;
    int           getLives()    const;
    PlayerState   getState()    const;
    int           getScore()    const;
    void          addScore(int points);

private:
    sf::Sprite    sprite;
    sf::Texture&  run1Tex;
    sf::Texture&  run2Tex;
    SoundManager& sounds;

    // --- Animation ---
    float animTimer    = 0.f;
    float animSpeed    = 0.12f;   // Plus rapide pour un feeling plus dynamique
    int   currentFrame = 0;
    bool  isMoving     = false;

    // --- État et invincibilité ---
    PlayerState state       = PlayerState::Alive;
    float hurtTimer         = 0.f;
    float hurtDuration      = 1.5f;  // 1.5 secondes d'invincibilité
    float blinkTimer        = 0.f;
    float blinkInterval     = 0.08f; // Clignote plus rapidement
    bool  visible           = true;

    // --- Vies & Score ---
    int lives = 3;
    int score = 0;

    // --- Physique de déplacement ---
    float speed            = 250.f;
    float gravity          = 1000.f;   // Gravité plus forte pour un saut plus réactif
    float jumpForce        = -480.f;   // Saut plus puissant
    float verticalSpeed    = 0.f;
    bool  isOnGround       = true;
    int   jumpsLeft        = 2;
    int   maxJumps         = 2;        // Double saut
    bool  jumpPressed      = false;
    float currentVelocityX = 0.f;      // Pour l'accélération progressive
};