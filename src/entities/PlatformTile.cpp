#include "PlatformTile.hpp"
#include <random>
#include <algorithm>

// ============================================================
// PlatformTile
// ============================================================

PlatformTile::PlatformTile(float x, float y, float width, float height, sf::Color color)
    : color(color)
{
    shape.setSize({width, height});
    shape.setPosition({x, y});
    shape.setFillColor(color);
    shape.setOutlineThickness(2.f);
    
    // Correction: utilisation de std::min pour éviter les dépassements
    uint8_t r = static_cast<uint8_t>(std::min(255, color.r + 30));
    uint8_t g = static_cast<uint8_t>(std::min(255, color.g + 40));
    uint8_t b = static_cast<uint8_t>(std::min(255, color.b + 70));
    shape.setOutlineColor(sf::Color(r, g, b));
}

void PlatformTile::draw(sf::RenderWindow& window) {
    window.draw(shape);
}

sf::FloatRect PlatformTile::getBounds() const {
    return shape.getGlobalBounds();
}

sf::Vector2f PlatformTile::getPosition() const {
    return shape.getPosition();
}

float PlatformTile::getWidth() const {
    return shape.getSize().x;
}

float PlatformTile::getHeight() const {
    return shape.getSize().y;
}

void PlatformTile::setPosition(float x, float y) {
    shape.setPosition({x, y});
}

void PlatformTile::move(float dx, float dy) {
    shape.move({dx, dy});
}

// ============================================================
// PlatformManager
// ============================================================

PlatformManager::PlatformManager() {
    // Sol de base plus haut (Y = 450 au lieu de 520)
}

void PlatformManager::generateLevel(int levelNumber) {
    clear();
    
    // Sol de base plus haut
    addPlatform(100.f, 40.f, 200.f, 20.f, sf::Color(80, 70, 50));
    
    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> distX(100.f, 700.f);
    // Plateformes aériennes entre Y = 200 et Y = 380 (plus hautes)
    std::uniform_real_distribution<float> distY(200.f, 380.f);
    std::uniform_real_distribution<float> distW(60.f, 150.f);
    
    // Nombre de plateformes selon le niveau
    int platformCount = 5 + levelNumber * 2;
    
    for (int i = 0; i < platformCount; ++i) {
        float x = distX(rng);
        float y = distY(rng);
        float width = distW(rng);
        float height = 20.f;
        
        // Éviter les chevauchements
        bool overlap = false;
        for (const auto& p : platforms) {
            if (std::abs(p.getPosition().x - x) < width) {
                overlap = true;
                break;
            }
        }
        
        if (!overlap) {
            sf::Color color;
            switch(levelNumber) {
                case 1: color = sf::Color(100, 80, 60); break;
                case 2: color = sf::Color(80, 100, 60); break;
                case 3: color = sf::Color(60, 80, 100); break;
                default: color = sf::Color(100, 80, 60);
            }
            addPlatform(x, y, width, height, color);
        }
    }
    
    // Ajouter des plateformes spéciales plus hautes
    if (levelNumber >= 2) {
        addPlatform(350.f, 320.f, 40.f, 20.f, sf::Color(150, 50, 50));   // Y = 320 au lieu de 400
        addPlatform(550.f, 270.f, 40.f, 20.f, sf::Color(150, 50, 50));   // Y = 270 au lieu de 350
    }
    
    if (levelNumber >= 3) {
        addPlatform(200.f, 220.f, 80.f, 20.f, sf::Color(50, 150, 150));  // Y = 220 au lieu de 300
        addPlatform(650.f, 300.f, 80.f, 20.f, sf::Color(50, 150, 150));  // Y = 300 au lieu de 380
    }
}

void PlatformManager::update(float dt, float scrollSpeed) {
    // Faire défiler toutes les plateformes
    for (auto& platform : platforms) {
        platform.move(-scrollSpeed * dt, 0.f);
    }
    
    // Supprimer les plateformes sorties à gauche
    platforms.erase(
        std::remove_if(platforms.begin(), platforms.end(),
            [](const PlatformTile& p) {
                return p.getPosition().x + p.getWidth() < 0.f;
            }),
        platforms.end());
    
    // Générer de nouvelles plateformes si nécessaire
    if (platforms.empty() || platforms.back().getPosition().x < 600.f) {
        std::mt19937 rng(std::random_device{}());
        // Nouvelles plateformes entre Y = 200 et Y = 380
        std::uniform_real_distribution<float> distY(200.f, 380.f);
        std::uniform_real_distribution<float> distW(80.f, 150.f);
        
        float lastX = platforms.empty() ? 800.f : platforms.back().getPosition().x;
        float newX = lastX + 200.f + (rand() % 150);
        float newY = distY(rng);
        float newW = distW(rng);
        
        addPlatform(newX, newY, newW, 20.f);
    }
}

void PlatformManager::draw(sf::RenderWindow& window) {
    for (auto& platform : platforms) {
        platform.draw(window);
    }
}

bool PlatformManager::checkCollision(const sf::FloatRect& playerBounds, sf::Vector2f& correction) {
    correction = {0.f, 0.f};
    bool collided = false;
    
    for (const auto& platform : platforms) {
        sf::FloatRect platformBounds = platform.getBounds();
        
        if (playerBounds.findIntersection(platformBounds)) {
            collided = true;
            
            // Calculer la pénétration
            float overlapLeft = (playerBounds.position.x + playerBounds.size.x) - platformBounds.position.x;
            float overlapRight = (platformBounds.position.x + platformBounds.size.x) - playerBounds.position.x;
            float overlapTop = (playerBounds.position.y + playerBounds.size.y) - platformBounds.position.y;
            float overlapBottom = (platformBounds.position.y + platformBounds.size.y) - playerBounds.position.y;
            
            // Trouver la plus petite pénétration
            float minX = std::min(overlapLeft, overlapRight);
            float minY = std::min(overlapTop, overlapBottom);
            
            if (minX < minY) {
                correction.x = (overlapLeft < overlapRight) ? -overlapLeft : overlapRight;
            } else {
                correction.y = (overlapTop < overlapBottom) ? -overlapTop : overlapBottom;
            }
            break;
        }
    }
    
    return collided;
}

bool PlatformManager::isOnGround(const sf::FloatRect& playerBounds, float& groundY) {
    // Vérifier si le joueur est sur une plateforme
    sf::FloatRect feetBounds;
    feetBounds.position.x = playerBounds.position.x + 10.f;
    feetBounds.position.y = playerBounds.position.y + playerBounds.size.y;
    feetBounds.size.x = playerBounds.size.x - 20.f;
    feetBounds.size.y = 5.f;
    
    for (const auto& platform : platforms) {
        sf::FloatRect platformBounds = platform.getBounds();
        
        if (feetBounds.findIntersection(platformBounds)) {
            groundY = platformBounds.position.y;
            return true;
        }
    }
    
    return false;
}

void PlatformManager::addPlatform(float x, float y, float width, float height, sf::Color color) {
    platforms.emplace_back(x, y, width, height, color);
}

void PlatformManager::clear() {
    platforms.clear();
}

void PlatformManager::reset() {
    clear();
    // Sol de base plus haut
    addPlatform(0.f, 450.f, 800.f, 20.f, sf::Color(80, 70, 50));
}