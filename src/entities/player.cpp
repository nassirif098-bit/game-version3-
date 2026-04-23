#include "Player.hpp"
#include "Obstacle.hpp"
#include "PlatformTile.hpp"
#include "../utils/Math.hpp"
#include <SFML/Window/Keyboard.hpp>

// Sol visible à Y=442, sprite scale 0.5 → hauteur ~45px
static constexpr float GROUND_Y = 442.f;

// ============================================================
//  CONSTRUCTEUR
// ============================================================
Player::Player(sf::Texture& run1, sf::Texture& run2, SoundManager& sounds)
    : sprite(run1),
      run1Tex(run1),
      run2Tex(run2),
      sounds(sounds)
{
    sprite.setPosition({100.f, GROUND_Y});
    sprite.setScale({0.6f, 0.6f});
}

// ============================================================
//  HANDLE INPUT - Version avec plateformes
// ============================================================
void Player::handleInput(float dt, const std::vector<PlatformTile>& platforms) {

    // Fade-out son de course (chaque frame)
    sounds.fadeStopRun(dt);

    // --------------------------------------------------------
    // ÉTAT BLESSÉ — clignotement
    // --------------------------------------------------------
    if (state == PlayerState::Hurt) {
        hurtTimer  += dt;
        blinkTimer += dt;
        if (blinkTimer >= blinkInterval) {
            blinkTimer = 0.f;
            visible    = !visible;
        }
        if (hurtTimer >= hurtDuration) {
            hurtTimer  = 0.f;
            blinkTimer = 0.f;
            visible    = true;
            state      = PlayerState::Alive;
        }
    }

    // --------------------------------------------------------
    // 1. GRAVITÉ
    // --------------------------------------------------------
    verticalSpeed += gravity * dt;
    sprite.move({0.f, verticalSpeed * dt});

    // --------------------------------------------------------
    // 2. COLLISION AVEC LES PLATEFORMES
    // --------------------------------------------------------
    bool onAnyPlatform = false;
    sf::FloatRect playerBounds = getBounds();

    for (const auto& platform : platforms) {
        sf::FloatRect platformBounds = platform.getBounds();
        
        // Vérifier si le joueur tombe sur la plateforme
        if (verticalSpeed >= 0.f && 
            playerBounds.findIntersection(platformBounds)) {
            
            float playerBottom = playerBounds.position.y + playerBounds.size.y;
            float platformTop = platformBounds.position.y;
            
            // Le joueur atterrit sur la plateforme
            if (playerBottom <= platformTop + 15.f && 
                playerBottom + verticalSpeed * dt >= platformTop) {
                
                sprite.setPosition({
                    sprite.getPosition().x,
                    platformTop - playerBounds.size.y
                });
                verticalSpeed = 0.f;
                onAnyPlatform = true;
                break;
            }
        }
    }

    // Si aucune plateforme n'est touchée, vérifier le sol par défaut
    if (!onAnyPlatform) {
        if (sprite.getPosition().y >= GROUND_Y) {
            sprite.setPosition({sprite.getPosition().x, GROUND_Y});
            verticalSpeed = 0.f;
            onAnyPlatform = true;
        }
    }

    isOnGround = onAnyPlatform;
    if (isOnGround) jumpsLeft = maxJumps;

    // --------------------------------------------------------
    // 3. SAUT — Up ou Space
    // --------------------------------------------------------
    bool jumpKeyHeld = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) ||
                       sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space);

    if (jumpKeyHeld && !jumpPressed && jumpsLeft > 0) {
        verticalSpeed = jumpForce;
        jumpsLeft--;
        isOnGround = false;
        sounds.playJump();
    }
    jumpPressed = jumpKeyHeld;

    // --------------------------------------------------------
    // 4. MOUVEMENT LATÉRAL (accélération progressive)
    // --------------------------------------------------------
    float targetMoveX = 0.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        targetMoveX = speed * 0.035f;
    
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        targetMoveX -= speed * 0.035f;

    // Accélération progressive pour un mouvement plus fluide
    currentVelocityX += (targetMoveX - currentVelocityX) * 10.f * dt;
    sprite.move({currentVelocityX * dt, 0.f});
    

    // Garde le joueur dans les limites de l'écran
    float px = sprite.getPosition().x;
    if (px < 20.f) {
        sprite.setPosition({20.f, sprite.getPosition().y});
        currentVelocityX = 0.f;
    }
    if (px > 760.f) {
        sprite.setPosition({760.f, sprite.getPosition().y});
        currentVelocityX = 0.f;
    }

    // --------------------------------------------------------
    // 5. ANIMATION DE COURSE
    // --------------------------------------------------------
    isMoving = true;
    sounds.playRun();

    animTimer += dt;
    if (animTimer >= animSpeed) {
        animTimer = 0.f;
        currentFrame = (currentFrame + 1) % 2;
        sprite.setTexture(currentFrame == 0 ? run1Tex : run2Tex, false);
    }
}

// ============================================================
//  HANDLE INPUT - Version avec obstacles (legacy)
// ============================================================
void Player::handleInput(float dt, const std::vector<Obstacle>& obstacles) {

    // Fade-out son de course (chaque frame)
    sounds.fadeStopRun(dt);

    // --------------------------------------------------------
    // ÉTAT BLESSÉ — clignotement
    // --------------------------------------------------------
    if (state == PlayerState::Hurt) {
        hurtTimer  += dt;
        blinkTimer += dt;
        if (blinkTimer >= blinkInterval) {
            blinkTimer = 0.f;
            visible    = !visible;
        }
        if (hurtTimer >= hurtDuration) {
            hurtTimer  = 0.f;
            blinkTimer = 0.f;
            visible    = true;
            state      = PlayerState::Alive;
        }
    }

    // --------------------------------------------------------
    // 1. GRAVITÉ
    // --------------------------------------------------------
    verticalSpeed += gravity * dt;
    sprite.move({0.f, verticalSpeed * dt});

    // --------------------------------------------------------
    // 2. DÉTECTION DU SOL
    // --------------------------------------------------------
    if (sprite.getPosition().y >= GROUND_Y) {
        sprite.setPosition({sprite.getPosition().x, GROUND_Y});
        verticalSpeed = 0.f;
        isOnGround = true;
    } else {
        isOnGround = false;
    }

    if (isOnGround) jumpsLeft = maxJumps;

    // --------------------------------------------------------
    // 3. SAUT
    // --------------------------------------------------------
    bool jumpKeyHeld = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) ||
                       sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space);

    if (jumpKeyHeld && !jumpPressed && jumpsLeft > 0) {
        verticalSpeed = jumpForce;
        jumpsLeft--;
        isOnGround = false;
        sounds.playJump();
    }
    jumpPressed = jumpKeyHeld;

    // --------------------------------------------------------
    // 4. MOUVEMENT LATÉRAL
    // --------------------------------------------------------
    float targetMoveX = 0.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        targetMoveX = speed * 0.035f;
    
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        targetMoveX -= speed * 0.035f;

    currentVelocityX += (targetMoveX - currentVelocityX) * 10.f * dt;
    sprite.move({currentVelocityX * dt, 0.f});
    
    sprite.setScale({0.7f, 0.7f});

    float px = sprite.getPosition().x;
    if (px < 20.f) {
        sprite.setPosition({20.f, sprite.getPosition().y});
        currentVelocityX = 0.f;
    }
    if (px > 760.f) {
        sprite.setPosition({760.f, sprite.getPosition().y});
        currentVelocityX = 0.f;
    }

    // --------------------------------------------------------
    // 5. ANIMATION
    // --------------------------------------------------------
    isMoving = true;
    sounds.playRun();

    animTimer += dt;
    if (animTimer >= animSpeed) {
        animTimer = 0.f;
        currentFrame = (currentFrame + 1) % 2;
        sprite.setTexture(currentFrame == 0 ? run1Tex : run2Tex, false);
    }
}

// ============================================================
//  PRENDRE UN DÉGÂT
// ============================================================
void Player::takeHit() {
    if (state == PlayerState::Hurt) return;
    lives--;
    sounds.playHurt();
    if (lives <= 0) {
        lives = 0;
        state = PlayerState::Dead;
    } else {
        state      = PlayerState::Hurt;
        hurtTimer  = 0.f;
        blinkTimer = 0.f;
        visible    = true;
    }
}

// ============================================================
//  DESSINER
// ============================================================
void Player::draw(sf::RenderWindow& window) {
    if (visible) window.draw(sprite);
}

// ============================================================
//  RÉINITIALISATION
// ============================================================
void Player::reset() {
    sprite.setPosition({100.f, GROUND_Y});
    sprite.setTexture(run1Tex, false);
    sprite.setScale({0.5f, 0.5f});
    sprite.setColor({255, 255, 255, 255});

    verticalSpeed = 0.f;
    isOnGround    = true;
    jumpsLeft     = maxJumps;
    jumpPressed   = false;
    currentFrame  = 0;
    animTimer     = 0.f;
    isMoving      = true;
    currentVelocityX = 0.f;

    lives      = 3;
    score      = 0;
    state      = PlayerState::Alive;
    hurtTimer  = 0.f;
    blinkTimer = 0.f;
    visible    = true;

    sounds.stopRun();
}

// ============================================================
//  GETTERS
// ============================================================
void          Player::addScore(int points) { score += points; }
int           Player::getScore()    const  { return score; }
sf::Vector2f  Player::getPosition() const  { return sprite.getPosition(); }
sf::FloatRect Player::getBounds()   const  { return sprite.getGlobalBounds(); }
PlayerState   Player::getState()    const  { return state; }
int           Player::getLives()    const  { return lives; }