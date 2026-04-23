#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <functional>

// ============================================================
//  Ending Types
// ============================================================
enum class EndingType {
    Classic,    // Normal victory ending
    Secret      // Hidden secret ending
};

// ============================================================
//  Ending Stats - Player performance data
// ============================================================
struct EndingStats {
    int score = 0;
    int coinsCollected = 0;
    float completionTime = 0.f;  // Time taken to complete
    int secretsFound = 0;        // Number of secret items found
    int totalSecrets = 0;        // Total secrets in game
};

// ============================================================
//  Particle System for visual effects
// ============================================================
class EndingParticle {
public:
    EndingParticle(sf::Vector2f pos, sf::Vector2f vel, sf::Color color);
    void update(float dt);
    void draw(sf::RenderWindow& window);
    bool isAlive() const { return life > 0.f; }
    
private:
    sf::CircleShape shape;
    sf::Vector2f velocity;
    float life = 1.f;
    float maxLife = 1.f;
};

// ============================================================
//  Ending System - Main class
// ============================================================
class EndingSystem {
public:
    EndingSystem();
    
    // Load fonts and setup
    bool loadFont(const std::string& fontPath);
    
    // Initialize ending with stats
    void setup(EndingType type, const EndingStats& stats);
    
    // Update animation and effects
    void update(float dt);
    
    // Draw everything
    void draw(sf::RenderWindow& window);
    
    // Handle user input (menu/replay)
    bool handleEvent(const sf::Event& event, sf::RenderWindow& window);
    
    // Check if ending is finished
    bool isFinished() const { return m_finished; }
    
    // Get user choice
    bool wantsReplay() const { return m_replay; }
    bool wantsMenu() const { return m_menu; }
    
    // Secret collectible tracking (called when player finds secret)
    void registerSecretFound() { m_tempSecretsFound++; }
    void resetSecretCounter() { m_tempSecretsFound = 0; }
    int getSecretsFound() const { return m_tempSecretsFound; }
    
private:
    // Setup different ending styles
    void setupClassicEnding();
    void setupSecretEnding();
    
    // Create visual effects
    void createFireworks(int count);
    void createMysticalParticles(int count);
    void updateParticles(float dt);
    void drawParticles(sf::RenderWindow& window);
    
    // UI Elements
    sf::Font m_font;
    bool m_fontLoaded = false;
    
    // Ending data
    EndingType m_type = EndingType::Classic;
    EndingStats m_stats;
    float m_animTimer = 0.f;
    float m_fadeAlpha = 0.f;
    bool m_fadingIn = true;
    bool m_finished = false;
    bool m_replay = false;
    bool m_menu = false;
    
    // Temporary secret tracking
    int m_tempSecretsFound = 0;
    
    // UI Panels
    sf::RectangleShape m_overlay;
    sf::RectangleShape m_panel;
    sf::RectangleShape m_panelGlow;
    sf::RectangleShape m_headerBand;
    
    // Text elements
    std::optional<sf::Text> m_titleText;
    std::optional<sf::Text> m_subtitleText;
    std::optional<sf::Text> m_scoreLabel;
    std::optional<sf::Text> m_scoreValue;
    std::optional<sf::Text> m_coinsLabel;
    std::optional<sf::Text> m_coinsValue;
    std::optional<sf::Text> m_timeLabel;
    std::optional<sf::Text> m_timeValue;
    std::optional<sf::Text> m_secretsLabel;
    std::optional<sf::Text> m_secretsValue;
    
    // Buttons
    struct Button {
        sf::RectangleShape shape;
        sf::RectangleShape highlight;
        std::optional<sf::Text> label;
        bool hovered = false;
    };
    Button m_btnReplay;
    Button m_btnMenu;
    
    // Particle effects
    std::vector<EndingParticle> m_particles;
    
    // Helper methods
    void centerTexts();
    void drawButton(sf::RenderWindow& window, const Button& btn);
    void updateButtonHover(Button& btn, sf::Vector2f mousePos);
    
    // Animation - player celebration
    float m_playerJumpOffset = 0.f;
    float m_playerJumpSpeed = 0.f;
    bool m_celebrating = false;
};