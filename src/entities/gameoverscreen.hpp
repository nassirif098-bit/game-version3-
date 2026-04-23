#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <optional>

enum class GameOverMode { Defeat, LevelComplete, Victory };

struct RewardInfo {
    std::string name;
    std::string description;
    int         bonusScore = 0;
    int         bonusLives = 0;
};

class GameOverScreen {
public:
    GameOverScreen();
    bool loadFont(const std::string& fontPath);
    // ✅ Charger l'image de fin (ending.png)
    void loadEndingImage(const std::string& imagePath);
    void setup(GameOverMode mode, int score, int level,
               int coinsCollected, const RewardInfo& reward = {});
    void update(float dt);
    void draw(sf::RenderWindow& window);
    bool handleEvent(const sf::Event& event, sf::RenderWindow& window);
    bool wantsRestart() const { return m_restart; }
    bool wantsMenu()    const { return m_menu; }
    bool wantsNext()    const { return m_next; }

private:
    void applyDefeatStyle();
    void applyLevelCompleteStyle();
    void applyVictoryStyle();
    void centerTexts();

    struct Particle {
        sf::CircleShape shape;
        sf::Vector2f    velocity;
        float           life    = 1.f;
        float           maxLife = 1.f;
    };
    void spawnParticles(int count, sf::Color color);
    void updateParticles(float dt);
    void drawParticles(sf::RenderWindow& window);

    sf::Font     m_font;
    bool         m_fontLoaded  = false;
    GameOverMode m_mode        = GameOverMode::Defeat;
    int          m_score       = 0;
    int          m_level       = 1;
    int          m_coins       = 0;
    RewardInfo   m_reward;

    float m_animTimer    = 0.f;
    float m_overlayAlpha = 0.f;
    bool  m_fadingIn     = true;

    sf::RectangleShape m_overlay;
    sf::RectangleShape m_panelGlow;
    sf::RectangleShape m_panel;
    sf::RectangleShape m_headerBand;
    sf::RectangleShape m_separator;
    sf::RectangleShape m_rewardBox;

    // ✅ Image de fin — affichée uniquement en mode Victory
    sf::Texture               m_endingTexture;
    std::optional<sf::Sprite> m_endingSprite;
    bool                      m_hasEndingImage = false;

    std::optional<sf::Text> m_titleText;
    std::optional<sf::Text> m_subtitleText;
    std::optional<sf::Text> m_scoreLabel;
    std::optional<sf::Text> m_scoreValue;
    std::optional<sf::Text> m_coinsLabel;
    std::optional<sf::Text> m_coinsValue;
    std::optional<sf::Text> m_levelLabel;
    std::optional<sf::Text> m_levelValue;
    std::optional<sf::Text> m_rewardHeader;
    std::optional<sf::Text> m_rewardName;
    std::optional<sf::Text> m_rewardDesc;

    struct Button {
        sf::RectangleShape      shape;
        sf::RectangleShape      highlight;
        std::optional<sf::Text> label;
        bool                    hovered = false;
    };

    Button m_btnAction;
    Button m_btnMenu;
    Button m_btnReplay;

    void drawButton(sf::RenderWindow& window, const Button& btn);
    void updateButtonHover(Button& btn, sf::Vector2f mousePos);

    bool m_restart = false;
    bool m_menu    = false;
    bool m_next    = false;

    std::vector<Particle> m_particles;
};