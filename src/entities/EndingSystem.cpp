#include "EndingSystem.hpp"
#include <cmath>
#include <algorithm>
#include <random>
#include <sstream>
#include <iomanip>

// ============================================================
//  Constants for UI layout
// ============================================================
static constexpr float PANEL_X = 150.f;
static constexpr float PANEL_Y = 80.f;
static constexpr float PANEL_W = 500.f;
static constexpr float PANEL_H = 440.f;
static constexpr float BTN_W = 180.f;
static constexpr float BTN_H = 45.f;
static constexpr float BTN_Y = 470.f;

// ============================================================
//  EndingParticle Implementation
// ============================================================
EndingParticle::EndingParticle(sf::Vector2f pos, sf::Vector2f vel, sf::Color color) {
    shape.setRadius(3.f);
    shape.setPosition(pos);
    shape.setFillColor(color);
    velocity = vel;
    maxLife = 1.f;
    life = maxLife;
}

void EndingParticle::update(float dt) {
    velocity.y += 200.f * dt; // Gravity
    shape.move(velocity * dt);
    life -= dt * 1.5f;
    
    // Fade out
    auto c = shape.getFillColor();
    uint8_t alpha = static_cast<uint8_t>(255 * (life / maxLife));
    shape.setFillColor({c.r, c.g, c.b, alpha});
}

void EndingParticle::draw(sf::RenderWindow& window) {
    if (life > 0.f) {
        window.draw(shape);
    }
}

// ============================================================
//  EndingSystem Implementation
// ============================================================
EndingSystem::EndingSystem() {
    // Setup overlay
    m_overlay.setSize({800.f, 600.f});
    m_overlay.setPosition({0.f, 0.f});
    m_overlay.setFillColor({0, 0, 0, 0});
    
    // Setup main panel
    m_panel.setSize({PANEL_W, PANEL_H});
    m_panel.setPosition({PANEL_X, PANEL_Y});
    m_panel.setFillColor({15, 15, 35, 240});
    m_panel.setOutlineThickness(2.f);
    m_panel.setOutlineColor({100, 100, 150, 200});
    
    // Setup glow effect
    m_panelGlow.setSize({PANEL_W + 20.f, PANEL_H + 20.f});
    m_panelGlow.setPosition({PANEL_X - 10.f, PANEL_Y - 10.f});
    m_panelGlow.setFillColor({0, 0, 0, 0});
    m_panelGlow.setOutlineThickness(3.f);
    
    // Setup header band
    m_headerBand.setSize({PANEL_W, 70.f});
    m_headerBand.setPosition({PANEL_X, PANEL_Y});
    
    // Setup buttons
    m_btnReplay.shape.setSize({BTN_W, BTN_H});
    m_btnReplay.shape.setPosition({PANEL_X + 50.f, BTN_Y});
    m_btnReplay.shape.setOutlineThickness(2.f);
    m_btnReplay.highlight.setSize({BTN_W + 6.f, BTN_H + 6.f});
    m_btnReplay.highlight.setPosition({PANEL_X + 47.f, BTN_Y - 3.f});
    
    m_btnMenu.shape.setSize({BTN_W, BTN_H});
    m_btnMenu.shape.setPosition({PANEL_X + PANEL_W - BTN_W - 50.f, BTN_Y});
    m_btnMenu.shape.setOutlineThickness(2.f);
    m_btnMenu.highlight.setSize({BTN_W + 6.f, BTN_H + 6.f});
    m_btnMenu.highlight.setPosition({PANEL_X + PANEL_W - BTN_W - 53.f, BTN_Y - 3.f});
}

bool EndingSystem::loadFont(const std::string& fontPath) {
    if (!m_font.openFromFile(fontPath)) return false;
    m_fontLoaded = true;
    
    // Create text objects
    auto createText = [&](unsigned size, sf::Color color) -> sf::Text {
        sf::Text t(m_font, "", size);
        t.setFillColor(color);
        return t;
    };
    
    m_titleText = createText(42, {255, 255, 255});
    m_subtitleText = createText(16, {180, 180, 220});
    m_scoreLabel = createText(18, {150, 150, 190});
    m_scoreValue = createText(18, {255, 215, 60});
    m_coinsLabel = createText(18, {150, 150, 190});
    m_coinsValue = createText(18, {255, 200, 50});
    m_timeLabel = createText(18, {150, 150, 190});
    m_timeValue = createText(18, {120, 190, 255});
    m_secretsLabel = createText(18, {150, 150, 190});
    m_secretsValue = createText(18, {255, 100, 200});
    
    m_btnReplay.label = createText(18, {255, 255, 255});
    m_btnMenu.label = createText(18, {200, 200, 220});
    
    return true;
}

void EndingSystem::setup(EndingType type, const EndingStats& stats) {
    m_type = type;
    m_stats = stats;
    m_animTimer = 0.f;
    m_fadeAlpha = 0.f;
    m_fadingIn = true;
    m_finished = false;
    m_replay = false;
    m_menu = false;
    m_celebrating = true;
    m_playerJumpOffset = 0.f;
    m_playerJumpSpeed = -400.f;
    m_particles.clear();
    
    // Setup based on ending type
    if (type == EndingType::Classic) {
        setupClassicEnding();
    } else {
        setupSecretEnding();
    }
    
    if (m_fontLoaded) {
        // Set text values
        m_scoreValue->setString(std::to_string(stats.score));
        m_coinsValue->setString(std::to_string(stats.coinsCollected));
        
        // Format time as MM:SS
        int minutes = static_cast<int>(stats.completionTime) / 60;
        int seconds = static_cast<int>(stats.completionTime) % 60;
        std::stringstream ss;
        ss << std::setw(2) << std::setfill('0') << minutes << ":"
           << std::setw(2) << std::setfill('0') << seconds;
        m_timeValue->setString(ss.str());
        
        // Show secrets if any were found
        if (stats.secretsFound > 0) {
            m_secretsLabel->setString("Secrets Found");
            m_secretsValue->setString(std::to_string(stats.secretsFound) + 
                                      "/" + std::to_string(stats.totalSecrets));
        } else {
            m_secretsLabel->setString("");
            m_secretsValue->setString("");
        }
        
        centerTexts();
    }
}

void EndingSystem::setupClassicEnding() {
    m_headerBand.setFillColor({20, 100, 180, 220});
    m_panelGlow.setOutlineColor({50, 150, 255, 150});
    m_panelGlow.setFillColor({50, 150, 255, 30});
    m_panel.setOutlineColor({80, 180, 255, 200});
    
    if (m_fontLoaded) {
        m_titleText->setString("VICTORY!");
        m_titleText->setFillColor({100, 220, 255});
        m_subtitleText->setString("You Escaped! Congratulations!");
        m_subtitleText->setFillColor({150, 200, 255});
        m_btnReplay.label->setString("Play Again");
        m_btnMenu.label->setString("Main Menu");
    }
    
    m_btnReplay.shape.setFillColor({20, 100, 180, 230});
    m_btnReplay.shape.setOutlineColor({50, 150, 255});
    m_btnMenu.shape.setFillColor({25, 25, 50, 220});
    m_btnMenu.shape.setOutlineColor({80, 80, 130});
    
    // Create celebratory fireworks
    createFireworks(50);
}

void EndingSystem::setupSecretEnding() {
    m_headerBand.setFillColor({100, 20, 140, 220});
    m_panelGlow.setOutlineColor({180, 80, 255, 150});
    m_panelGlow.setFillColor({180, 80, 255, 40});
    m_panel.setOutlineColor({160, 100, 200, 200});
    
    if (m_fontLoaded) {
        m_titleText->setString("???");
        m_titleText->setFillColor({200, 100, 255});
        m_subtitleText->setString("You found the hidden truth...");
        m_subtitleText->setFillColor({180, 150, 220});
        m_btnReplay.label->setString("Play Again");
        m_btnMenu.label->setString("Main Menu");
        
        // Add mysterious effect to title
        m_titleText->setOutlineThickness(2.f);
        m_titleText->setOutlineColor({255, 100, 255, 200});
    }
    
    m_btnReplay.shape.setFillColor({80, 20, 130, 230});
    m_btnReplay.shape.setOutlineColor({180, 80, 255});
    m_btnMenu.shape.setFillColor({25, 25, 50, 220});
    m_btnMenu.shape.setOutlineColor({80, 80, 130});
    
    // Create mystical particles
    createMysticalParticles(100);
}

void EndingSystem::createFireworks(int count) {
    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> distX(100.f, 700.f);
    std::uniform_real_distribution<float> distY(100.f, 400.f);
    std::uniform_real_distribution<float> distVel(-200.f, 200.f);
    std::uniform_int_distribution<int> distColor(0, 5);
    
    sf::Color colors[] = {
        {255, 50, 50},   // Red
        {50, 255, 50},   // Green
        {50, 50, 255},   // Blue
        {255, 255, 50},  // Yellow
        {255, 50, 255},  // Purple
        {50, 255, 255}   // Cyan
    };
    
    for (int i = 0; i < count; i++) {
        sf::Vector2f pos(distX(rng), distY(rng));
        sf::Vector2f vel(distVel(rng), -distVel(rng) - 100.f);
        m_particles.emplace_back(pos, vel, colors[distColor(rng)]);
    }
}

void EndingSystem::createMysticalParticles(int count) {
    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> distX(0.f, 800.f);
    std::uniform_real_distribution<float> distY(0.f, 600.f);
    std::uniform_real_distribution<float> distVel(-150.f, 150.f);
    
    sf::Color mysticColors[] = {
        {180, 80, 255},   // Purple
        {100, 50, 200},   // Dark Purple
        {200, 100, 255},  // Light Purple
        {150, 60, 220}    // Medium Purple
    };
    
    for (int i = 0; i < count; i++) {
        sf::Vector2f pos(distX(rng), distY(rng));
        sf::Vector2f vel(distVel(rng), distVel(rng) - 50.f);
        m_particles.emplace_back(pos, vel, mysticColors[i % 4]);
    }
}

void EndingSystem::update(float dt) {
    m_animTimer += dt;
    
    // Fade in effect
    if (m_fadingIn) {
        m_fadeAlpha += dt * 300.f;
        if (m_fadeAlpha >= 180.f) {
            m_fadeAlpha = 180.f;
            m_fadingIn = false;
        }
        m_overlay.setFillColor({0, 0, 0, static_cast<uint8_t>(m_fadeAlpha)});
    }
    
    // Title pulse animation
    if (m_fontLoaded && m_titleText) {
        float pulse = 0.5f + std::sin(m_animTimer * 3.f) * 0.1f;
        unsigned size = static_cast<unsigned>(42.f + pulse * 6.f);
        m_titleText->setCharacterSize(size);
        
        if (m_type == EndingType::Secret) {
            // Secret ending - color shift effect
            float hue = std::sin(m_animTimer * 2.f) * 0.5f + 0.5f;
            uint8_t r = static_cast<uint8_t>(150 + hue * 105);
            uint8_t g = static_cast<uint8_t>(50 + hue * 50);
            uint8_t b = static_cast<uint8_t>(200 + hue * 55);
            m_titleText->setFillColor({r, g, b});
        }
        
        centerTexts();
    }
    
    // Panel glow pulse
    float glow = std::sin(m_animTimer * 2.f) * 8.f;
    m_panelGlow.setSize({PANEL_W + 20.f + glow, PANEL_H + 20.f + glow});
    m_panelGlow.setPosition({PANEL_X - 10.f - glow/2.f, PANEL_Y - 10.f - glow/2.f});
    
    // Update particles
    updateParticles(dt);
    
    // Celebration animation (simulated player jump)
    if (m_celebrating) {
        m_playerJumpSpeed += 800.f * dt;
        m_playerJumpOffset += m_playerJumpSpeed * dt;
        
        if (m_playerJumpOffset > 0.f) {
            m_playerJumpOffset = 0.f;
            m_playerJumpSpeed = -400.f; // Bounce again
            if (m_animTimer > 1.5f) {
                m_celebrating = false;
            }
        }
    }
}

void EndingSystem::updateParticles(float dt) {
    for (auto& p : m_particles) {
        p.update(dt);
    }
    
    m_particles.erase(
        std::remove_if(m_particles.begin(), m_particles.end(),
            [](const EndingParticle& p) { return !p.isAlive(); }),
        m_particles.end());
}

bool EndingSystem::handleEvent(const sf::Event& event, sf::RenderWindow& window) {
    if (const auto* e = event.getIf<sf::Event::MouseMoved>()) {
        sf::Vector2f mp = {static_cast<float>(e->position.x),
                           static_cast<float>(e->position.y)};
        updateButtonHover(m_btnReplay, mp);
        updateButtonHover(m_btnMenu, mp);
    }
    
    if (event.is<sf::Event::MouseButtonPressed>()) {
        auto ip = sf::Mouse::getPosition(window);
        sf::Vector2f mp = {static_cast<float>(ip.x), static_cast<float>(ip.y)};
        
        if (m_btnReplay.shape.getGlobalBounds().contains(mp)) {
            m_replay = true;
            m_finished = true;
            return true;
        }
        if (m_btnMenu.shape.getGlobalBounds().contains(mp)) {
            m_menu = true;
            m_finished = true;
            return true;
        }
    }
    return false;
}

void EndingSystem::draw(sf::RenderWindow& window) {
    window.draw(m_overlay);
    window.draw(m_panelGlow);
    window.draw(m_panel);
    window.draw(m_headerBand);
    
    if (m_fontLoaded) {
        window.draw(*m_titleText);
        window.draw(*m_subtitleText);
        window.draw(*m_scoreLabel);
        window.draw(*m_scoreValue);
        window.draw(*m_coinsLabel);
        window.draw(*m_coinsValue);
        window.draw(*m_timeLabel);
        window.draw(*m_timeValue);
        
        if (m_stats.secretsFound > 0) {
            window.draw(*m_secretsLabel);
            window.draw(*m_secretsValue);
        }
    }
    
    drawButton(window, m_btnReplay);
    drawButton(window, m_btnMenu);
    drawParticles(window);
}

void EndingSystem::drawButton(sf::RenderWindow& window, const Button& btn) {
    if (btn.hovered) window.draw(btn.highlight);
    window.draw(btn.shape);
    if (m_fontLoaded && btn.label) window.draw(*btn.label);
}

void EndingSystem::updateButtonHover(Button& btn, sf::Vector2f mp) {
    btn.hovered = btn.shape.getGlobalBounds().contains(mp);
    auto c = btn.shape.getOutlineColor();
    btn.highlight.setOutlineThickness(btn.hovered ? 2.f : 0.f);
    btn.highlight.setOutlineColor({c.r, c.g, c.b, btn.hovered ? uint8_t(120) : uint8_t(0)});
    btn.highlight.setFillColor({c.r, c.g, c.b, btn.hovered ? uint8_t(20) : uint8_t(0)});
}

void EndingSystem::centerTexts() {
    if (!m_fontLoaded) return;
    
    auto centerH = [&](sf::Text& t, float cx, float y) {
        auto b = t.getLocalBounds();
        t.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
        t.setPosition({cx, y});
    };
    
    auto alignRight = [&](sf::Text& t, float rx, float y) {
        auto b = t.getLocalBounds();
        t.setOrigin({b.position.x + b.size.x, 0.f});
        t.setPosition({rx, y});
    };
    
    centerH(*m_titleText, PANEL_X + PANEL_W / 2.f, PANEL_Y + 40.f);
    centerH(*m_subtitleText, PANEL_X + PANEL_W / 2.f, PANEL_Y + 85.f);
    
    float lx = PANEL_X + 80.f;
    float rx = PANEL_X + PANEL_W - 80.f;
    float row1 = PANEL_Y + 180.f;
    float row2 = row1 + 35.f;
    float row3 = row2 + 35.f;
    float row4 = row3 + 35.f;
    
    m_scoreLabel->setPosition({lx, row1});
    m_coinsLabel->setPosition({lx, row2});
    m_timeLabel->setPosition({lx, row3});
    
    alignRight(*m_scoreValue, rx, row1);
    alignRight(*m_coinsValue, rx, row2);
    alignRight(*m_timeValue, rx, row3);
    
    if (m_stats.secretsFound > 0) {
        m_secretsLabel->setPosition({lx, row4});
        alignRight(*m_secretsValue, rx, row4);
    }
    
    auto centerInBtn = [](sf::Text& t, const sf::RectangleShape& btn) {
        auto b = t.getLocalBounds();
        auto p = btn.getPosition();
        auto s = btn.getSize();
        t.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
        t.setPosition({p.x + s.x / 2.f, p.y + s.y / 2.f});
    };
    centerInBtn(*m_btnReplay.label, m_btnReplay.shape);
    centerInBtn(*m_btnMenu.label, m_btnMenu.shape);
}

void EndingSystem::drawParticles(sf::RenderWindow& window) {
    for (auto& p : m_particles) {  // Remove 'const' here
        p.draw(window);
    }
}