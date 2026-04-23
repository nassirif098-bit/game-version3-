// ============================================================
// FILE: EndingCutscene.cpp  —  SFML 3 compatible
// Fixes:
//   1. m_playerSprite / m_animalSprite → std::optional, accès via -> et *
//   2. setTexture() remplacé par emplace() sur l'optional
//   3. #include <algorithm> ajouté pour std::remove_if
// ============================================================
#include "EndingCutscene.hpp"
#include <cmath>
#include <random>
#include <algorithm>   // ✅ Fix: nécessaire pour std::remove_if

EndingCutscene::EndingCutscene() {
    m_overlay.setSize({800.f, 600.f});
    m_overlay.setPosition({0.f, 0.f});
    m_overlay.setFillColor({0, 0, 0, 0});

    m_panel.setSize({700.f, 120.f});
    m_panel.setPosition({50.f, 420.f});
    m_panel.setFillColor({0, 0, 0, 200});
    m_panel.setOutlineThickness(2.f);
    m_panel.setOutlineColor({100, 200, 255, 150});

    m_dialogueLines = {
        "Where are you, little one?",
        "I've been searching everywhere...",
        "Wait... I hear something!",
        "There you are! I found you!",
        "I missed you so much!",
        "Let's go home together."
    };

    // ✅ Fix: les optionals sont vides ici — initialisés dans loadAssets()
    //    On ne touche pas à m_playerSprite / m_animalSprite dans le constructeur
}

bool EndingCutscene::loadAssets(const std::string& fontPath, const std::string& animalTexturePath) {
    if (!m_font.openFromFile(fontPath)) return false;
    m_fontLoaded = true;

    m_dialogueText = sf::Text(m_font, "", 24);
    m_dialogueText->setFillColor({255, 255, 200});
    m_dialogueText->setOutlineColor(sf::Color::Black);
    m_dialogueText->setOutlineThickness(1.f);

    // ✅ Fix: sf::Sprite n'existe qu'avec une texture en SFML 3.
    //    On utilise emplace() sur l'optional pour construire le sprite avec sa texture.
    if (!m_animalTex.loadFromFile(animalTexturePath)) {
        // Pas de texture — on laisse l'optional vide, on le vérifie dans draw()
        return true;
    }
    m_animalSprite.emplace(m_animalTex);   // ✅ construction avec texture
    m_animalSprite->setScale({0.5f, 0.5f});

    return true;
}

void EndingCutscene::start() {
    m_state = SceneState::FadeIn;
    m_timer = 0.f;
    m_alpha = 0.f;
    m_finished = false;
    m_currentLine = 0;
    m_lineTimer = 0.f;
    m_playerX = 50.f;
    m_animalX = 800.f;
    m_runningRight = true;

    // ✅ Fix: vérification has_value() avant d'accéder via ->
    if (m_playerSprite.has_value()) {
        m_playerSprite->setPosition({m_playerX, m_playerY});
    }
    if (m_animalSprite.has_value()) {
        m_animalSprite->setPosition({m_animalX, m_animalY});
    }

    spawnParticles();
}

void EndingCutscene::spawnParticles() {
    std::mt19937 rng(std::random_device{}());
    for (int i = 0; i < 50; i++) {
        Particle p;
        p.shape.setRadius(3.f);
        p.shape.setFillColor({255, 200, 100, 200});
        p.shape.setPosition({static_cast<float>(rand() % 800), static_cast<float>(rand() % 600)});
        p.velocity = {static_cast<float>(rand() % 100 - 50), static_cast<float>(rand() % 100 - 50)};
        p.life = 1.f;
        m_particles.push_back(p);
    }
}

void EndingCutscene::update(float dt) {
    if (dt > 0.033f) dt = 0.033f;

    m_timer += dt;
    m_lineTimer += dt;

    // Update dialogue line
    if (m_lineTimer > 2.5f && m_currentLine < (int)m_dialogueLines.size() - 1) {
        m_lineTimer = 0.f;
        m_currentLine++;
        if (m_fontLoaded && m_dialogueText) {
            m_dialogueText->setString(m_dialogueLines[m_currentLine]);
            auto b = m_dialogueText->getLocalBounds();
            m_dialogueText->setOrigin({b.position.x + b.size.x / 2.f, 0.f});
            m_dialogueText->setPosition({400.f, 445.f});
        }
    }

    switch (m_state) {
        case SceneState::FadeIn:
            m_alpha += dt * 255.f;
            if (m_alpha >= 255.f) {
                m_alpha = 255.f;
                m_state = SceneState::Running;
                m_timer = 0.f;
                if (m_fontLoaded && m_dialogueText) {
                    m_dialogueText->setString(m_dialogueLines[0]);
                    auto b = m_dialogueText->getLocalBounds();
                    m_dialogueText->setOrigin({b.position.x + b.size.x / 2.f, 0.f});
                    m_dialogueText->setPosition({400.f, 445.f});
                }
            }
            m_overlay.setFillColor({0, 0, 0, static_cast<uint8_t>(255 - m_alpha)});
            break;

        case SceneState::Running:
            updateRunning(dt);
            if (m_playerX >= 600.f) {
                m_state = SceneState::Searching;
                m_timer = 0.f;
            }
            break;

        case SceneState::Searching:
            updateSearching(dt);
            if (m_timer > 2.f) {
                m_state = SceneState::Finding;
                m_timer = 0.f;
            }
            break;

        case SceneState::Finding:
            updateFinding(dt);
            if (m_timer > 1.5f) {
                m_state = SceneState::Reunion;
                m_timer = 0.f;
            }
            break;

        case SceneState::Reunion:
            updateReunion(dt);
            if (m_timer > 3.f) {
                m_state = SceneState::FadeOut;
                m_timer = 0.f;
            }
            break;

        case SceneState::FadeOut:
            m_alpha += dt * 255.f;
            if (m_alpha >= 255.f) {
                m_finished = true;
            }
            m_overlay.setFillColor({0, 0, 0, static_cast<uint8_t>(m_alpha)});
            break;
    }

    updateParticles(dt);
}

void EndingCutscene::updateRunning(float dt) {
    m_playerX += 200.f * dt;
    float bounce = std::sin(m_timer * 20.f) * 3.f;

    if (m_playerSprite.has_value()) {
        m_playerSprite->setPosition({m_playerX, m_playerY + bounce});
        if (m_runningRight) {
            m_playerSprite->setScale({0.6f, 0.6f});
        }
    }
}

void EndingCutscene::updateSearching(float dt) {
    float headTurn = std::sin(m_timer * 3.f) * 5.f;

    if (m_playerSprite.has_value()) {
        m_playerSprite->setScale({0.6f, 0.6f});
        m_playerSprite->setPosition({m_playerX, m_playerY + headTurn});
    }
}

void EndingCutscene::updateFinding(float dt) {
    m_animalX -= 300.f * dt;
    if (m_animalX < m_playerX + 50.f) {
        m_animalX = m_playerX + 50.f;
    }

    if (m_animalSprite.has_value()) {
        float bounce = std::sin(m_timer * 15.f) * 5.f;
        m_animalSprite->setPosition({m_animalX, m_animalY + bounce});
    }
}

void EndingCutscene::updateReunion(float dt) {
    float jump = std::abs(std::sin(m_timer * 8.f)) * 20.f;

    if (m_playerSprite.has_value()) {
        m_playerSprite->setPosition({m_playerX, m_playerY - jump});
    }
    if (m_animalSprite.has_value()) {
        m_animalSprite->setPosition({m_animalX, m_animalY - jump});
    }

    // Heart particles
    if (rand() % 5 == 0) {
        Particle p;
        p.shape.setRadius(4.f);
        p.shape.setFillColor({255, 100, 150, 255});
        p.shape.setPosition({m_playerX + 30.f, m_playerY - 30.f});
        p.velocity = {static_cast<float>(rand() % 100 - 50), -100.f - (rand() % 100)};
        p.life = 1.f;
        m_particles.push_back(p);
    }
}

void EndingCutscene::updateParticles(float dt) {
    for (auto& p : m_particles) {
        p.shape.move(p.velocity * dt);
        p.velocity.y += 100.f * dt;
        p.life -= dt;
        uint8_t alpha = static_cast<uint8_t>(255 * p.life);
        auto color = p.shape.getFillColor();
        p.shape.setFillColor({color.r, color.g, color.b, alpha});
    }

    // ✅ Fix: std::remove_if nécessite #include <algorithm>
    m_particles.erase(
        std::remove_if(m_particles.begin(), m_particles.end(),
            [](const Particle& p) { return p.life <= 0.f; }),
        m_particles.end());
}

void EndingCutscene::draw(sf::RenderWindow& window) {
    // Background
    sf::RectangleShape darkBg({800.f, 600.f});
    darkBg.setFillColor({20, 20, 40});
    window.draw(darkBg);

    // Ground
    sf::RectangleShape ground({800.f, 100.f});
    ground.setPosition({0.f, 500.f});
    ground.setFillColor({60, 80, 40});
    window.draw(ground);

    // Moon
    sf::CircleShape moon(40.f);
    moon.setPosition({650.f, 60.f});
    moon.setFillColor({220, 220, 180});
    window.draw(moon);

    drawParticles(window);

    // ✅ Fix: on vérifie has_value() avant de draw avec *
    if (m_playerSprite.has_value()) {
        window.draw(*m_playerSprite);
    }
    if (m_animalSprite.has_value()) {
        window.draw(*m_animalSprite);
    }

    window.draw(m_panel);
    if (m_fontLoaded && m_dialogueText) {
        window.draw(*m_dialogueText);
    }

    window.draw(m_overlay);
}

void EndingCutscene::drawParticles(sf::RenderWindow& window) {
    for (auto& p : m_particles) {
        window.draw(p.shape);
    }
}

bool EndingCutscene::handleEvent(const sf::Event& event) {
    if (event.is<sf::Event::KeyPressed>() || event.is<sf::Event::MouseButtonPressed>()) {
        m_finished = true;
        return true;
    }
    return false;
}
