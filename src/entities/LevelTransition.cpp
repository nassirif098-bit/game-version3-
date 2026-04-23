// ============================================================
// NEW FILE: LevelTransition.cpp
// ============================================================
#include "LevelTransition.hpp"
#include <cmath>
#include <random>

LevelTransition::LevelTransition() {
    m_overlay.setSize({800.f, 600.f});
    m_overlay.setPosition({0.f, 0.f});
    m_overlay.setFillColor({0, 0, 0, 0});
    
    m_panel.setSize({500.f, 300.f});
    m_panel.setPosition({150.f, 150.f});
    m_panel.setFillColor({20, 20, 50, 240});
    m_panel.setOutlineThickness(3.f);
    m_panel.setOutlineColor({100, 200, 255, 200});
    
    m_panelGlow.setSize({520.f, 320.f});
    m_panelGlow.setPosition({140.f, 140.f});
    m_panelGlow.setFillColor({0, 0, 0, 0});
    m_panelGlow.setOutlineThickness(4.f);
    m_panelGlow.setOutlineColor({50, 150, 255, 100});
    
    m_headerBand.setSize({500.f, 80.f});
    m_headerBand.setPosition({150.f, 150.f});
    m_headerBand.setFillColor({30, 80, 150, 220});
}

bool LevelTransition::loadFont(const std::string& fontPath) {
    if (!m_font.openFromFile(fontPath)) return false;
    m_fontLoaded = true;
    
    m_titleText = sf::Text(m_font, "LEVEL COMPLETE!", 48);
    m_titleText->setFillColor({100, 220, 255});
    m_titleText->setOutlineColor(sf::Color::Black);
    m_titleText->setOutlineThickness(2.f);
    
    m_levelText = sf::Text(m_font, "", 32);
    m_levelText->setFillColor({200, 200, 255});
    
    m_coinsText = sf::Text(m_font, "", 24);
    m_coinsText->setFillColor({255, 215, 60});
    
    m_pressText = sf::Text(m_font, "Press any key to continue...", 18);
    m_pressText->setFillColor({150, 150, 200});
    
    return true;
}

void LevelTransition::start(int levelNumber, int coinsCollected, int targetCoins) {
    m_levelNumber = levelNumber;
    m_coinsCollected = coinsCollected;
    m_targetCoins = targetCoins;
    m_active = true;
    m_finished = false;
    m_nextLevel = false;
    m_timer = 0.f;
    m_alpha = 0.f;
    
    if (m_fontLoaded) {
        m_levelText->setString("Level " + std::to_string(levelNumber) + " Complete!");
        m_coinsText->setString("Coins: " + std::to_string(coinsCollected) + " / " + std::to_string(targetCoins));
        
        // Center texts
        auto centerText = [&](sf::Text& t, float y) {
            auto b = t.getLocalBounds();
            t.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
            t.setPosition({400.f, y});
        };
        
        centerText(*m_titleText, 210.f);
        centerText(*m_levelText, 280.f);
        centerText(*m_coinsText, 340.f);
        
        auto pb = m_pressText->getLocalBounds();
        m_pressText->setOrigin({pb.position.x + pb.size.x / 2.f, 0.f});
        m_pressText->setPosition({400.f, 430.f});
    }
    
    spawnParticles();
}

void LevelTransition::spawnParticles() {
    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> distX(0.f, 800.f);
    std::uniform_real_distribution<float> distY(0.f, 600.f);
    
    for (int i = 0; i < 100; i++) {
        sf::CircleShape p(2.f + (rand() % 4));
        p.setPosition({distX(rng), distY(rng)});
        p.setFillColor({60, 200, 255, 200});
        m_particles.push_back(p);
    }
}

void LevelTransition::update(float dt) {
    if (!m_active) return;
    
    m_timer += dt;
    
    // Fade in
    if (m_timer < 0.5f) {
        m_alpha = (m_timer / 0.5f) * 180.f;
        m_overlay.setFillColor({0, 0, 0, static_cast<uint8_t>(m_alpha)});
    } else {
        m_overlay.setFillColor({0, 0, 0, 180});
    }
    
    // Glow pulse
    float pulse = std::sin(m_timer * 3.f) * 5.f;
    m_panelGlow.setSize({520.f + pulse, 320.f + pulse});
    m_panelGlow.setPosition({140.f - pulse/2.f, 140.f - pulse/2.f});
    
    // Blinking press text
    if (m_timer > 1.f) {
        float alpha = 150.f + std::sin(m_timer * 5.f) * 105.f;
        m_pressText->setFillColor({150, 150, 200, static_cast<uint8_t>(alpha)});
    }
    
    updateParticles(dt);
}

void LevelTransition::updateParticles(float dt) {
    for (auto& p : m_particles) {
        p.move({(rand() % 100 - 50) * dt, (rand() % 100 - 50) * dt});
        
        // Reset particles that go off screen
        if (p.getPosition().x < -20.f || p.getPosition().x > 820.f ||
            p.getPosition().y < -20.f || p.getPosition().y > 620.f) {
            p.setPosition({static_cast<float>(rand() % 800), static_cast<float>(rand() % 600)});
        }
    }
}

void LevelTransition::draw(sf::RenderWindow& window) {
    if (!m_active) return;
    
    window.draw(m_overlay);
    drawParticles(window);
    window.draw(m_panelGlow);
    window.draw(m_panel);
    window.draw(m_headerBand);
    
    if (m_fontLoaded) {
        window.draw(*m_titleText);
        window.draw(*m_levelText);
        window.draw(*m_coinsText);
        if (m_timer > 1.f) {
            window.draw(*m_pressText);
        }
    }
}

void LevelTransition::drawParticles(sf::RenderWindow& window) {
    for (auto& p : m_particles) {
        window.draw(p);
    }
}