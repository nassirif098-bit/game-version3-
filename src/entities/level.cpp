#include "Level.hpp"
#include "PlatformTile.hpp"
#include <algorithm>
#include <cmath>

Level::Level() : rng(std::random_device{}()) {
    spawnTimer = 0.f;
    spawnDelay = 0.6f;
}

void Level::load(const LevelConfig& cfg, const sf::Texture& coinTex) {
    config = cfg;
    coinTexture = &coinTex;
    coins.clear();
    enemies.clear();
    coinsCollected = 0;   // ✅ reset compteur au début du niveau
    spawnTimer = 0.f;
    spawnDelay = 0.6f;
    spawnCoins(coinTex);
}

void Level::load(const LevelConfig& cfg, sf::Texture& enemyTex, const sf::Texture& coinTex) {
    config = cfg;
    coinTexture = &coinTex;
    coins.clear();
    coinsCollected = 0;
    spawnTimer = 0.f;
    spawnDelay = 0.6f;
    buildPlatforms();
    buildEnemies(enemyTex);
    spawnCoins(coinTex);
}

void Level::buildPlatforms() {
    obstacles.clear();
    obstacles.emplace_back(0.f, 520.f, 800.f, 40.f, false);
}

void Level::buildEnemies(sf::Texture& enemyTex) {
    enemies.clear();
    if (config.levelNumber == 1) {
        enemies.emplace_back(enemyTex, sf::Vector2f{600.f, 475.f});
    } else if (config.levelNumber == 2) {
        enemies.emplace_back(enemyTex, sf::Vector2f{450.f, 475.f});
        enemies.emplace_back(enemyTex, sf::Vector2f{680.f, 475.f});
    } else if (config.levelNumber == 3) {
        enemies.emplace_back(enemyTex, sf::Vector2f{350.f, 475.f});
        enemies.emplace_back(enemyTex, sf::Vector2f{560.f, 475.f});
        enemies.emplace_back(enemyTex, sf::Vector2f{720.f, 475.f});
    }
}

void Level::spawnCoins(const sf::Texture& coinTex) {
    coins.clear();
    coinTexture = &coinTex;
    // Pas de coins initiaux au sol — spawn dynamique uniquement
}

void Level::spawnCoin() {
    if (!coinTexture) return;
    std::uniform_real_distribution<float> distX(100.f, 750.f);
    float x = distX(rng);
    coins.emplace_back(*coinTexture, sf::Vector2f(x, 488.f));
}

void Level::spawnCoinNearPlatforms(const std::vector<PlatformTile>& platforms) {
    if (!coinTexture) return;
    if (spawnTimer <= 0.f && (int)coins.size() < 25) {
        if (!platforms.empty()) {
            int idx = rand() % platforms.size();
            const auto& platform = platforms[idx];
            float coinX = platform.getPosition().x + platform.getWidth() / 2.f;
            float coinY = platform.getPosition().y - 18.f;
            if (coinX > 50.f && coinX < 780.f && coinY > 100.f && coinY < 500.f) {
                coins.emplace_back(*coinTexture, sf::Vector2f(coinX, coinY));
                spawnTimer = spawnDelay;
            }
        } else {
            std::uniform_real_distribution<float> distX(100.f, 750.f);
            float x = distX(rng);
            coins.emplace_back(*coinTexture, sf::Vector2f(x, 488.f));
            spawnTimer = spawnDelay;
        }
    }
    if (spawnTimer > 0.f) spawnTimer -= 0.016f;
}

void Level::update(float dt, sf::Vector2f playerPos) {
    for (auto& e : enemies) e.update(dt, playerPos);
    for (auto& c : coins)   c.update(dt, config.scrollSpeed);

    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
        [](const Enemy& e) { return !e.isAlive(); }), enemies.end());

    // ✅ Compter les coins collectés AVANT de les supprimer
    for (const auto& c : coins) {
        if (c.isCollected()) coinsCollected++;
    }

    coins.erase(std::remove_if(coins.begin(), coins.end(),
        [](const Coin& c) { return c.isOffScreen() || c.isCollected(); }), coins.end());
}

void Level::updateWithPlatforms(float dt, float scrollSpeed, const std::vector<PlatformTile>& platforms) {
    config.scrollSpeed = scrollSpeed;

    for (auto& c : coins) c.update(dt, scrollSpeed);

    // ✅ Incrémenter le compteur persistant avant suppression
    for (const auto& c : coins) {
        if (c.isCollected()) coinsCollected++;
    }

    coins.erase(std::remove_if(coins.begin(), coins.end(),
        [](const Coin& c) { return c.isOffScreen() || c.isCollected(); }), coins.end());

    if (spawnTimer > 0.f) spawnTimer -= dt;

    // Spawn dynamique — limité à l'objectif du niveau
    int totalOnScreen = (int)coins.size();
    int stillNeeded   = config.coinCount - coinsCollected;

    if (spawnTimer <= 0.f && totalOnScreen < 10 && stillNeeded > 0) {
        if (!platforms.empty()) {
            int idx = rand() % platforms.size();
            const auto& platform = platforms[idx];
            float coinX = platform.getPosition().x + platform.getWidth() / 2.f;
            float coinY = platform.getPosition().y - 18.f;
            if (coinX > 50.f && coinX < 780.f && coinY > 100.f && coinY < 500.f) {
                coins.emplace_back(*coinTexture, sf::Vector2f(coinX, coinY));
                spawnTimer = spawnDelay;
            }
        } else {
            coins.emplace_back(*coinTexture, sf::Vector2f(780.f, 488.f));
            spawnTimer = spawnDelay;
        }
    }

    for (auto& e : enemies) e.update(dt, {400.f, 400.f});
    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
        [](const Enemy& e) { return !e.isAlive(); }), enemies.end());
}

void Level::updateNoEnemies(float dt, float scrollSpeed) {
    config.scrollSpeed = scrollSpeed;
    for (auto& c : coins) c.update(dt, scrollSpeed);

    for (const auto& c : coins) {
        if (c.isCollected()) coinsCollected++;
    }

    coins.erase(std::remove_if(coins.begin(), coins.end(),
        [](const Coin& c) { return c.isOffScreen() || c.isCollected(); }), coins.end());

    if (spawnTimer > 0.f) spawnTimer -= dt;

    if (spawnTimer <= 0.f && (int)coins.size() < 20) {
        std::uniform_real_distribution<float> distX(750.f, 800.f);
        float x = distX(rng);
        coins.emplace_back(*coinTexture, sf::Vector2f(x, 488.f));
        spawnTimer = spawnDelay;
    }
}

void Level::draw(sf::RenderWindow& window) {
    for (auto& o : obstacles) o.draw(window);
    for (auto& c : coins)     c.draw(window);
    for (auto& e : enemies)   e.draw(window);
}

void Level::reset(const sf::Texture& coinTex) {
    coinsCollected = 0;
    coins.clear();
    coinTexture = &coinTex;
    spawnTimer = 0.f;
    for (auto& e : enemies) e.reset();
    spawnCoins(coinTex);
}

bool Level::isComplete() const {
    return coinsCollected >= config.coinCount;
}

int Level::getCoinsLeft() const {
    return config.coinCount - coinsCollected;
}

// ✅ Retourne directement la variable persistante
int Level::getCoinsCollected() const {
    return coinsCollected;
}

LevelConfig LevelFactory::makeLevel1() {
    LevelConfig c;
    c.levelNumber = 1;
    c.coinCount = 20;
    c.scrollSpeed = 150.f;
    c.completionReward = {"Extra Life!", "+1 life!", 150, 1};
    return c;
}

LevelConfig LevelFactory::makeLevel2() {
    LevelConfig c;
    c.levelNumber = 2;
    c.coinCount = 30;
    c.scrollSpeed = 180.f;
    c.completionReward = {"Score Boost!", "+300 points!", 300, 0};
    return c;
}

LevelConfig LevelFactory::makeLevel3() {
    LevelConfig c;
    c.levelNumber = 3;
    c.coinCount = 40;
    c.scrollSpeed = 200.f;
    c.completionReward = {"Champion!", "Game Complete!", 500, 0};
    return c;
}

LevelConfig LevelFactory::getLevel(int n) {
    switch (n) {
        case 1:  return makeLevel1();
        case 2:  return makeLevel2();
        case 3:  return makeLevel3();
        default: return makeLevel3();
    }
}
