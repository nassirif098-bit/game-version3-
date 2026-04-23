#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <random>
#include "Obstacle.hpp"
#include "Coin.hpp"
#include "Enemy.hpp"

// ============================================================
//  Reward — reward given to player at level completion
// ============================================================
struct Reward {
    std::string name;        // Name of the reward
    std::string description; // Description shown to player
    int         bonusScore;  // Bonus points awarded
    int         bonusLives;  // Bonus lives (0 if no life)
};

// ============================================================
//  LevelConfig — level configuration data
// ============================================================
struct LevelConfig {
    int         levelNumber   = 1;
    float       scrollSpeed   = 200.f;  // Background scroll speed
    int         coinCount     = 20;     // How many coins needed to complete level
    std::string bgTexturePath = "";     // Level background path
    Reward      completionReward;       // End-of-level reward
};

// Forward declaration
class PlatformTile;

// ============================================================
//  Level — manages complete level state with infinite coins
// ============================================================
class Level {
public:
    Level();
    
    // Initialize level with configuration and textures
    void load(const LevelConfig& config, const sf::Texture& coinTex);
    void load(const LevelConfig& config, sf::Texture& enemyTex, const sf::Texture& coinTex);
    
    // Update level logic with platform collision for coin spawning
    void update(float dt, sf::Vector2f playerPos);
    void updateWithPlatforms(float dt, float scrollSpeed, const std::vector<PlatformTile>& platforms);
    void updateNoEnemies(float dt, float scrollSpeed);
    
    // Draw all level elements
    void draw(sf::RenderWindow& window);
    
    // Reset level
    void reset(const sf::Texture& coinTex);
    
    // Coin collection tracking
    void incrementCollectedCoins() { coinsCollected++; }
    
    // --- Getters ---
    std::vector<Coin>& getCoins() { return coins; }
    const std::vector<Coin>& getCoins() const { return coins; }
    std::vector<Enemy>& getEnemies() { return enemies; }
    const std::vector<Enemy>& getEnemies() const { return enemies; }
    std::vector<Obstacle>& getObstacles() { return obstacles; }
    
    bool   isComplete()        const;
    int    getCoinsLeft()      const;
    int    getCoinsCollected() const;
    int    getTotalCoins()     const { return config.coinCount; }
    int    getTargetCoins()    const { return config.coinCount; }
    const Reward& getReward()  const { return config.completionReward; }
    int    getLevelNumber()    const { return config.levelNumber; }
    float  getScrollSpeed()    const { return config.scrollSpeed; }

private:
    LevelConfig         config;
    std::vector<Coin>   coins;
    std::vector<Enemy>  enemies;
    std::vector<Obstacle> obstacles;
    const sf::Texture*  coinTexture = nullptr;
    int                 coinsCollected = 0;
    
    // Random generation for infinite coins
    std::mt19937 rng{std::random_device{}()};
    float spawnTimer = 0.f;
    float spawnDelay = 0.6f; // Spawn a coin every 0.6 seconds
    
    // Level building methods
    void buildPlatforms();
    void buildEnemies(sf::Texture& enemyTex);
    void spawnCoins(const sf::Texture& coinTex);
    
    // Spawn a single coin near a platform
    void spawnCoinNearPlatforms(const std::vector<PlatformTile>& platforms);
    void spawnCoin();
};

// ============================================================
//  LevelFactory — creates configurations for each level
// ============================================================
namespace LevelFactory {
    LevelConfig makeLevel1();
    LevelConfig makeLevel2();
    LevelConfig makeLevel3();
    LevelConfig getLevel(int n);
}