#include "GameOverScreen.hpp"
#include <cmath>
#include <cstdlib>
#include <algorithm>

static constexpr float PANEL_X = 130.f;
static constexpr float PANEL_Y =  75.f;
static constexpr float PANEL_W = 540.f;
static constexpr float PANEL_H = 450.f;
static constexpr float BTN_W   = 155.f;
static constexpr float BTN_H   =  48.f;
static constexpr float BTN_Y   = 475.f;

static constexpr float BTN1_X  = PANEL_X + 20.f;
static constexpr float BTN2_X  = PANEL_X + PANEL_W / 2.f - BTN_W / 2.f;
static constexpr float BTN3_X  = PANEL_X + PANEL_W - BTN_W - 20.f;

// ============================================================
//  CONSTRUCTOR
// ============================================================
GameOverScreen::GameOverScreen() {
    m_overlay.setSize({800.f, 600.f});
    m_overlay.setPosition({0.f, 0.f});
    m_overlay.setFillColor({0, 0, 0, 0});

    m_panelGlow.setSize({PANEL_W + 20.f, PANEL_H + 20.f});
    m_panelGlow.setPosition({PANEL_X - 10.f, PANEL_Y - 10.f});

    m_panel.setSize({PANEL_W, PANEL_H});
    m_panel.setPosition({PANEL_X, PANEL_Y});
    m_panel.setFillColor({12, 12, 28, 245});
    m_panel.setOutlineThickness(1.5f);
    m_panel.setOutlineColor({60, 60, 100, 200});

    m_headerBand.setSize({PANEL_W, 70.f});
    m_headerBand.setPosition({PANEL_X, PANEL_Y});

    m_separator.setSize({PANEL_W - 60.f, 1.5f});
    m_separator.setPosition({PANEL_X + 30.f, PANEL_Y + 200.f});

    m_rewardBox.setSize({PANEL_W - 60.f, 80.f});
    m_rewardBox.setPosition({PANEL_X + 30.f, PANEL_Y + 310.f});
    m_rewardBox.setOutlineThickness(1.f);

    m_btnAction.shape.setSize({BTN_W, BTN_H});
    m_btnAction.shape.setPosition({BTN1_X, BTN_Y});
    m_btnAction.shape.setOutlineThickness(2.f);
    m_btnAction.highlight.setSize({BTN_W + 6.f, BTN_H + 6.f});
    m_btnAction.highlight.setPosition({BTN1_X - 3.f, BTN_Y - 3.f});
    m_btnAction.highlight.setFillColor(sf::Color::Transparent);

    m_btnReplay.shape.setSize({BTN_W, BTN_H});
    m_btnReplay.shape.setPosition({BTN2_X, BTN_Y});
    m_btnReplay.shape.setOutlineThickness(2.f);
    m_btnReplay.highlight.setSize({BTN_W + 6.f, BTN_H + 6.f});
    m_btnReplay.highlight.setPosition({BTN2_X - 3.f, BTN_Y - 3.f});
    m_btnReplay.highlight.setFillColor(sf::Color::Transparent);

    m_btnMenu.shape.setSize({BTN_W, BTN_H});
    m_btnMenu.shape.setPosition({BTN3_X, BTN_Y});
    m_btnMenu.shape.setOutlineThickness(2.f);
    m_btnMenu.highlight.setSize({BTN_W + 6.f, BTN_H + 6.f});
    m_btnMenu.highlight.setPosition({BTN3_X - 3.f, BTN_Y - 3.f});
    m_btnMenu.highlight.setFillColor(sf::Color::Transparent);
}

// ============================================================
//  LOAD ENDING IMAGE
// ============================================================
void GameOverScreen::loadEndingImage(const std::string& imagePath) {
    if (!m_endingTexture.loadFromFile(imagePath)) return;
    m_hasEndingImage = true;
    m_endingSprite.emplace(m_endingTexture);

    // ✅ Scale pour tenir dans 260x195px, centré dans le panel
    constexpr float maxW = 260.f;
    constexpr float maxH = 195.f;
    float scaleX = maxW / m_endingTexture.getSize().x;
    float scaleY = maxH / m_endingTexture.getSize().y;
    float scale  = std::min(scaleX, scaleY);
    m_endingSprite->setScale({scale, scale});

    float imgW = m_endingTexture.getSize().x * scale;
    float imgH = m_endingTexture.getSize().y * scale;
    // Positionné en bas du panel, au-dessus des boutons
    m_endingSprite->setPosition({
        PANEL_X + (PANEL_W - imgW) / 2.f,
        PANEL_Y + 260.f
    });
}

// ============================================================
//  LOAD FONT
// ============================================================
bool GameOverScreen::loadFont(const std::string& fontPath) {
    if (!m_font.openFromFile(fontPath)) return false;
    m_fontLoaded = true;

    auto mk = [&](unsigned size, sf::Color color) -> sf::Text {
        sf::Text t(m_font, "", size);
        t.setFillColor(color);
        return t;
    };

    m_titleText    = mk(46, {255, 255, 255});
    m_subtitleText = mk(16, {180, 180, 220});
    m_scoreLabel   = mk(18, {150, 150, 190});
    m_scoreValue   = mk(18, {255, 215, 60});
    m_coinsLabel   = mk(18, {150, 150, 190});
    m_coinsValue   = mk(18, {255, 200, 50});
    m_levelLabel   = mk(18, {150, 150, 190});
    m_levelValue   = mk(18, {120, 190, 255});
    m_rewardHeader = mk(14, {200, 200, 200});
    m_rewardName   = mk(20, {100, 255, 180});
    m_rewardDesc   = mk(14, {160, 230, 200});

    m_btnAction.label = mk(16, {255, 255, 255});
    m_btnReplay.label = mk(16, {255, 255, 180});
    m_btnMenu.label   = mk(16, {200, 200, 220});

    return true;
}

// ============================================================
//  SETUP
// ============================================================
void GameOverScreen::setup(GameOverMode mode, int score, int level,
                           int coinsCollected, const RewardInfo& reward)
{
    m_mode    = mode;
    m_score   = score;
    m_level   = level;
    m_coins   = coinsCollected;
    m_reward  = reward;

    m_restart      = false;
    m_menu         = false;
    m_next         = false;
    m_animTimer    = 0.f;
    m_overlayAlpha = 0.f;
    m_fadingIn     = true;
    m_particles.clear();

    switch (mode) {
        case GameOverMode::Defeat:        applyDefeatStyle();        break;
        case GameOverMode::LevelComplete: applyLevelCompleteStyle(); break;
        case GameOverMode::Victory:       applyVictoryStyle();       break;
    }

    if (!m_fontLoaded) return;

    m_scoreLabel->setString("Score");
    m_scoreValue->setString(std::to_string(score));
    m_coinsLabel->setString("Pieces collectees");
    m_coinsValue->setString(std::to_string(coinsCollected));
    m_levelLabel->setString("Niveau atteint");
    m_levelValue->setString(std::to_string(level) + " / 3");

    if (!reward.name.empty()) {
        m_rewardHeader->setString("RECOMPENSE OBTENUE");
        m_rewardName->setString(reward.name);
        m_rewardDesc->setString(reward.description);
    } else {
        m_rewardHeader->setString("");
        m_rewardName->setString("");
        m_rewardDesc->setString("");
    }

    centerTexts();
}

// ============================================================
//  STYLES
// ============================================================
void GameOverScreen::applyDefeatStyle() {
    m_headerBand.setFillColor({120, 20, 20, 220});
    m_panelGlow.setFillColor({180, 30, 30, 50});
    m_panelGlow.setOutlineThickness(3.f);
    m_panelGlow.setOutlineColor({220, 50, 50, 100});
    m_separator.setFillColor({180, 50, 50, 180});
    m_rewardBox.setFillColor({60, 10, 10, 120});
    m_rewardBox.setOutlineColor({150, 40, 40, 150});

    if (m_fontLoaded) {
        m_titleText->setString("GAME OVER");
        m_titleText->setFillColor({255, 70, 70});
        m_subtitleText->setString("Tu t'es bien battu(e). Essaie encore !");
        m_subtitleText->setFillColor({200, 140, 140});
        m_btnAction.label->setString("Rejouer");
        m_btnMenu.label->setString("Menu");
    }

    m_btnAction.shape.setFillColor({130, 25, 25, 230});
    m_btnAction.shape.setOutlineColor({220, 60, 60});
    m_btnMenu.shape.setFillColor({25, 25, 50, 220});
    m_btnMenu.shape.setOutlineColor({80, 80, 130});

    m_btnAction.shape.setPosition({PANEL_X + 80.f, BTN_Y});
    m_btnAction.highlight.setPosition({PANEL_X + 77.f, BTN_Y - 3.f});
    m_btnMenu.shape.setPosition({PANEL_X + PANEL_W - BTN_W - 80.f, BTN_Y});
    m_btnMenu.highlight.setPosition({PANEL_X + PANEL_W - BTN_W - 83.f, BTN_Y - 3.f});

    spawnParticles(25, {200, 50, 50, 200});
}

void GameOverScreen::applyLevelCompleteStyle() {
    m_headerBand.setFillColor({15, 80, 150, 220});
    m_panelGlow.setFillColor({20, 100, 200, 50});
    m_panelGlow.setOutlineThickness(3.f);
    m_panelGlow.setOutlineColor({50, 160, 255, 100});
    m_separator.setFillColor({50, 180, 255, 200});
    m_rewardBox.setFillColor({10, 50, 100, 120});
    m_rewardBox.setOutlineColor({40, 140, 220, 150});

    if (m_fontLoaded) {
        m_titleText->setString("NIVEAU " + std::to_string(m_level) + " TERMINE !");
        m_titleText->setFillColor({80, 220, 255});
        m_subtitleText->setString("Choisis ta prochaine action :");
        m_subtitleText->setFillColor({140, 200, 230});
        m_btnAction.label->setString("Suivant");
        m_btnReplay.label->setString("Rejouer");
        m_btnMenu.label->setString("Menu");
    }

    m_btnAction.shape.setFillColor({15, 90, 160, 230});
    m_btnAction.shape.setOutlineColor({50, 180, 255});
    m_btnReplay.shape.setFillColor({100, 80, 10, 230});
    m_btnReplay.shape.setOutlineColor({255, 200, 50});
    m_btnMenu.shape.setFillColor({25, 25, 50, 220});
    m_btnMenu.shape.setOutlineColor({80, 80, 130});

    m_btnAction.shape.setPosition({BTN1_X, BTN_Y});
    m_btnAction.highlight.setPosition({BTN1_X - 3.f, BTN_Y - 3.f});
    m_btnReplay.shape.setPosition({BTN2_X, BTN_Y});
    m_btnReplay.highlight.setPosition({BTN2_X - 3.f, BTN_Y - 3.f});
    m_btnMenu.shape.setPosition({BTN3_X, BTN_Y});
    m_btnMenu.highlight.setPosition({BTN3_X - 3.f, BTN_Y - 3.f});

    spawnParticles(50, {60, 200, 255, 200});
}

void GameOverScreen::applyVictoryStyle() {
    m_headerBand.setFillColor({80, 20, 140, 220});
    m_panelGlow.setFillColor({120, 30, 200, 50});
    m_panelGlow.setOutlineThickness(4.f);
    m_panelGlow.setOutlineColor({180, 80, 255, 100});

    // ✅ En Victory avec image : separator et rewardBox remontés
    // pour laisser de la place à l'image en bas
    m_separator.setFillColor({180, 100, 255, 200});
    m_rewardBox.setFillColor({40, 10, 80, 120});
    m_rewardBox.setOutlineColor({140, 60, 200, 150});

    if (m_fontLoaded) {
        m_titleText->setString("VICTOIRE !");
        m_titleText->setFillColor({220, 120, 255});
        m_subtitleText->setString("Tu as complete tous les niveaux. Bravo !");
        m_subtitleText->setFillColor({180, 150, 220});
        m_btnAction.label->setString("Rejouer");
        m_btnMenu.label->setString("Menu");
    }

    m_btnAction.shape.setFillColor({80, 20, 130, 230});
    m_btnAction.shape.setOutlineColor({180, 80, 255});
    m_btnMenu.shape.setFillColor({25, 25, 50, 220});
    m_btnMenu.shape.setOutlineColor({80, 80, 130});

    m_btnAction.shape.setPosition({PANEL_X + 80.f, BTN_Y});
    m_btnAction.highlight.setPosition({PANEL_X + 77.f, BTN_Y - 3.f});
    m_btnMenu.shape.setPosition({PANEL_X + PANEL_W - BTN_W - 80.f, BTN_Y});
    m_btnMenu.highlight.setPosition({PANEL_X + PANEL_W - BTN_W - 83.f, BTN_Y - 3.f});

    spawnParticles(70, {200, 100, 255, 200});
}

// ============================================================
//  CENTER TEXTS
// ============================================================
void GameOverScreen::centerTexts() {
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

    centerH(*m_titleText,    PANEL_X + PANEL_W / 2.f, PANEL_Y + 35.f);
    { auto b = m_subtitleText->getLocalBounds();
      m_subtitleText->setOrigin({b.position.x + b.size.x / 2.f, 0.f});
      m_subtitleText->setPosition({PANEL_X + PANEL_W / 2.f, PANEL_Y + 82.f}); }

    // ✅ En Victory avec image, les stats sont compactées en haut
    float lx   = PANEL_X + 60.f;
    float rx   = PANEL_X + PANEL_W - 60.f;
    float row1 = PANEL_Y + 120.f;
    float row2 = row1 + 28.f;
    float row3 = row2 + 28.f;

    if (m_mode != GameOverMode::Victory) {
        row1 = PANEL_Y + 215.f;
        row2 = row1 + 32.f;
        row3 = row2 + 32.f;
    }

    m_scoreLabel->setPosition({lx, row1});
    m_coinsLabel->setPosition({lx, row2});
    m_levelLabel->setPosition({lx, row3});
    alignRight(*m_scoreValue, rx, row1);
    alignRight(*m_coinsValue, rx, row2);
    alignRight(*m_levelValue, rx, row3);

    float rby = m_rewardBox.getPosition().y;
    centerH(*m_rewardHeader, PANEL_X + PANEL_W / 2.f, rby + 6.f);
    centerH(*m_rewardName,   PANEL_X + PANEL_W / 2.f, rby + 28.f);
    centerH(*m_rewardDesc,   PANEL_X + PANEL_W / 2.f, rby + 55.f);

    auto centerInBtn = [](sf::Text& t, const sf::RectangleShape& btn) {
        auto b = t.getLocalBounds();
        auto p = btn.getPosition();
        auto s = btn.getSize();
        t.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
        t.setPosition({p.x + s.x / 2.f, p.y + s.y / 2.f});
    };
    centerInBtn(*m_btnAction.label, m_btnAction.shape);
    if (m_mode == GameOverMode::LevelComplete)
        centerInBtn(*m_btnReplay.label, m_btnReplay.shape);
    centerInBtn(*m_btnMenu.label, m_btnMenu.shape);
}

// ============================================================
//  UPDATE
// ============================================================
void GameOverScreen::update(float dt) {
    m_animTimer += dt;

    if (m_fadingIn) {
        m_overlayAlpha += dt * 500.f;
        if (m_overlayAlpha >= 180.f) { m_overlayAlpha = 180.f; m_fadingIn = false; }
        m_overlay.setFillColor({0, 0, 0, static_cast<uint8_t>(m_overlayAlpha)});
    }

    if (m_fontLoaded) {
        float pulse   = std::sin(m_animTimer * 2.8f);
        unsigned size = static_cast<unsigned>(44.f + pulse * 4.f);
        m_titleText->setCharacterSize(size);
        auto b = m_titleText->getLocalBounds();
        m_titleText->setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
        m_titleText->setPosition({PANEL_X + PANEL_W / 2.f, PANEL_Y + 35.f});
    }

    float gp = std::sin(m_animTimer * 1.8f) * 6.f;
    m_panelGlow.setSize({PANEL_W + 20.f + gp, PANEL_H + 20.f + gp});
    m_panelGlow.setPosition({PANEL_X - 10.f - gp / 2.f, PANEL_Y - 10.f - gp / 2.f});

    // ✅ Légère oscillation de l'image en Victory
    if (m_mode == GameOverMode::Victory && m_hasEndingImage && m_endingSprite.has_value()) {
        constexpr float maxW = 260.f;
        constexpr float maxH = 195.f;
        float scaleX = maxW / m_endingTexture.getSize().x;
        float scaleY = maxH / m_endingTexture.getSize().y;
        float scale  = std::min(scaleX, scaleY);
        float imgW   = m_endingTexture.getSize().x * scale;
        float bob    = std::sin(m_animTimer * 2.f) * 3.f;
        m_endingSprite->setPosition({
            PANEL_X + (PANEL_W - imgW) / 2.f,
            PANEL_Y + 260.f + bob
        });
    }

    updateParticles(dt);
}

// ============================================================
//  HANDLE EVENT
// ============================================================
bool GameOverScreen::handleEvent(const sf::Event& event, sf::RenderWindow& window) {
    if (const auto* e = event.getIf<sf::Event::MouseMoved>()) {
        sf::Vector2f mp = {static_cast<float>(e->position.x),
                           static_cast<float>(e->position.y)};
        updateButtonHover(m_btnAction, mp);
        updateButtonHover(m_btnMenu,   mp);
        if (m_mode == GameOverMode::LevelComplete)
            updateButtonHover(m_btnReplay, mp);
    }

    if (event.is<sf::Event::MouseButtonPressed>()) {
        auto ip = sf::Mouse::getPosition(window);
        sf::Vector2f mp = {static_cast<float>(ip.x), static_cast<float>(ip.y)};

        if (m_btnAction.shape.getGlobalBounds().contains(mp)) {
            if (m_mode == GameOverMode::LevelComplete) m_next    = true;
            else                                       m_restart = true;
            return true;
        }
        if (m_mode == GameOverMode::LevelComplete &&
            m_btnReplay.shape.getGlobalBounds().contains(mp)) {
            m_restart = true;
            return true;
        }
        if (m_btnMenu.shape.getGlobalBounds().contains(mp)) {
            m_menu = true;
            return true;
        }
    }
    return false;
}

// ============================================================
//  DRAW
// ============================================================
void GameOverScreen::draw(sf::RenderWindow& window) {
    window.draw(m_overlay);
    window.draw(m_panelGlow);
    window.draw(m_panel);
    window.draw(m_headerBand);
    window.draw(m_separator);

    if (!m_reward.name.empty()) window.draw(m_rewardBox);

    if (m_fontLoaded) {
        window.draw(*m_titleText);
        window.draw(*m_subtitleText);
        window.draw(*m_scoreLabel);
        window.draw(*m_scoreValue);
        window.draw(*m_coinsLabel);
        window.draw(*m_coinsValue);
        window.draw(*m_levelLabel);
        window.draw(*m_levelValue);
        if (!m_reward.name.empty()) {
            window.draw(*m_rewardHeader);
            window.draw(*m_rewardName);
            window.draw(*m_rewardDesc);
        }
    }

    // ✅ Image de fin — uniquement en Victory
    if (m_mode == GameOverMode::Victory && m_hasEndingImage && m_endingSprite.has_value()) {
        window.draw(*m_endingSprite);
    }

    drawButton(window, m_btnAction);
    if (m_mode == GameOverMode::LevelComplete)
        drawButton(window, m_btnReplay);
    drawButton(window, m_btnMenu);
    drawParticles(window);
}

void GameOverScreen::drawButton(sf::RenderWindow& window, const Button& btn) {
    if (btn.hovered) window.draw(btn.highlight);
    window.draw(btn.shape);
    if (m_fontLoaded && btn.label) window.draw(*btn.label);
}

void GameOverScreen::updateButtonHover(Button& btn, sf::Vector2f mp) {
    btn.hovered = btn.shape.getGlobalBounds().contains(mp);
    auto c = btn.shape.getOutlineColor();
    btn.highlight.setOutlineThickness(btn.hovered ? 2.f : 0.f);
    btn.highlight.setOutlineColor({c.r, c.g, c.b, btn.hovered ? uint8_t(120) : uint8_t(0)});
    btn.highlight.setFillColor({c.r, c.g, c.b, btn.hovered ? uint8_t(20)  : uint8_t(0)});
}

void GameOverScreen::spawnParticles(int count, sf::Color color) {
    for (int i = 0; i < count; ++i) {
        Particle p;
        p.shape.setRadius(2.f + (rand() % 4));
        p.shape.setFillColor(color);
        p.shape.setPosition({static_cast<float>(rand() % 800),
                             static_cast<float>(rand() % 600)});
        p.velocity = {static_cast<float>(rand() % 200 - 100),
                      static_cast<float>(-(rand() % 200 + 50))};
        p.maxLife = 0.8f + static_cast<float>(rand() % 100) / 100.f;
        p.life    = p.maxLife;
        m_particles.push_back(p);
    }
}

void GameOverScreen::updateParticles(float dt) {
    for (auto& p : m_particles) {
        p.velocity.y += 120.f * dt;
        p.shape.move(p.velocity * dt);
        p.life -= dt;
        float ratio = std::max(0.f, p.life / p.maxLife);
        auto c = p.shape.getFillColor();
        p.shape.setFillColor({c.r, c.g, c.b, static_cast<uint8_t>(200.f * ratio)});
    }
    m_particles.erase(
        std::remove_if(m_particles.begin(), m_particles.end(),
            [](const Particle& p) { return p.life <= 0.f; }),
        m_particles.end());
}

void GameOverScreen::drawParticles(sf::RenderWindow& window) {
    for (const auto& p : m_particles) window.draw(p.shape);
}