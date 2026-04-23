// ============================================================
// NEW FILE: LevelTransition.hpp
// ============================================================
#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <optional>

class LevelTransition {
public:
    LevelTransition();
    bool loadFont(const std::string& fontPath);
    void start(int levelNumber, int coinsCollected, int targetCoins);
    void update(float dt);
    void draw(sf::RenderWindow& window);
    bool isFinished() const { return m_finished && m_alpha >= 255.f; }
    bool wantsNext() const { return m_nextLevel; }
    
private:
    sf::Font m_font;
    bool m_fontLoaded = false;
    bool m_active = false;
    bool m_finished = false;
    bool m_nextLevel = false;
    float m_timer = 0.f;
    float m_alpha = 0.f;
    int m_levelNumber = 1;
    int m_coinsCollected = 0;
    int m_targetCoins = 0;
    
    sf::RectangleShape m_overlay;
    sf::RectangleShape m_panel;
    sf::RectangleShape m_panelGlow;
    sf::RectangleShape m_headerBand;
    
    std::optional<sf::Text> m_titleText;
    std::optional<sf::Text> m_levelText;
    std::optional<sf::Text> m_coinsText;
    std::optional<sf::Text> m_pressText;
    
    std::vector<sf::CircleShape> m_particles;
    void spawnParticles();
    void updateParticles(float dt);
    void drawParticles(sf::RenderWindow& window);
};