// ============================================================
// FILE: EndingCutscene.hpp  —  SFML 3 compatible
// Fix: sf::Sprite membres → std::optional<sf::Sprite>
//      car SFML 3 supprime le constructeur par défaut de sf::Sprite
// ============================================================
#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <string>
#include <optional>

class EndingCutscene {
public:
    EndingCutscene();
    bool loadAssets(const std::string& fontPath, const std::string& animalTexturePath);
    void start();
    void update(float dt);
    void draw(sf::RenderWindow& window);
    bool isFinished() const { return m_finished; }
    bool handleEvent(const sf::Event& event);

private:
    enum class SceneState {
        FadeIn,
        Running,
        Searching,
        Finding,
        Reunion,
        FadeOut
    };

    struct Particle {
        sf::CircleShape shape;
        sf::Vector2f velocity;
        float life;
    };

    SceneState m_state = SceneState::FadeIn;
    bool m_finished = false;
    float m_timer = 0.f;
    float m_alpha = 0.f;

    // Visual elements
    sf::Font m_font;
    bool m_fontLoaded = false;
    sf::Texture m_animalTex;

    // ✅ SFML 3 fix: std::optional car sf::Sprite n'a plus de constructeur par défaut.
    // On les initialise dans loadAssets() après avoir chargé les textures.
    std::optional<sf::Sprite> m_playerSprite;
    std::optional<sf::Sprite> m_animalSprite;

    sf::RectangleShape m_overlay;
    sf::RectangleShape m_panel;

    // Texts
    std::optional<sf::Text> m_dialogueText;
    std::vector<std::string> m_dialogueLines;
    int m_currentLine = 0;
    float m_lineTimer = 0.f;

    // Particles for emotional effect
    std::vector<Particle> m_particles;
    void spawnParticles();
    void updateParticles(float dt);
    void drawParticles(sf::RenderWindow& window);

    // Animation positions
    float m_playerX = 50.f;
    float m_playerY = 450.f;
    float m_animalX = 800.f;
    float m_animalY = 450.f;
    bool m_runningRight = true;

    void updateRunning(float dt);
    void updateSearching(float dt);
    void updateFinding(float dt);
    void updateReunion(float dt);
};
