#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <cmath>
#include <vector>
#include <random>
#include <algorithm>
#include <sstream>

#include "entities/Player.hpp"
#include "entities/Bullet.hpp"
#include "entities/Obstacle.hpp"
#include "entities/ObstacleRunner.hpp"
#include "entities/Enemy.hpp"
#include "entities/Coin.hpp"
#include "entities/Level.hpp"
#include "entities/GameOverScreen.hpp"
#include "entities/PlatformTile.hpp"
#include "entities/SecretCollectible.hpp"
#include "utils/SoundManager.hpp"
#include "utils/Math.hpp"

// ============================================================
//  États du jeu
// ============================================================
enum class GameState {
    Intro,      
    Menu,
    About,
    Playing,
    LevelComplete,
    GameOver,
    Cutscene
};

// ============================================================
//  Structure pour les particules de célébration
// ============================================================
struct CelebrationParticle {
    sf::CircleShape shape;
    sf::Vector2f velocity;
    float life;
};

int main() {

    // ============================================================
    // 1. FENÊTRE
    // ============================================================
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 8;
    sf::RenderWindow window(sf::VideoMode({800, 600}), "My Game",
                            sf::State::Windowed, settings);   // ✅ ligne manquante
    window.setFramerateLimit(60);
    // ============================================================
    // 2. SONS
    // ============================================================
    SoundManager sounds;
    if (!sounds.loadAll()) return -1;
    
    // Charger sons supplémentaires
    sf::SoundBuffer victoryBuffer;
    bool hasVictorySound = victoryBuffer.loadFromFile("Assets/victory.wav");
    std::optional<sf::Sound> victorySound;
    if (hasVictorySound) {
        victorySound.emplace(victoryBuffer);
    }

    sf::SoundBuffer levelCompleteBuffer;
    bool hasLevelCompleteSound = levelCompleteBuffer.loadFromFile("Assets/level_complete.wav");
    std::optional<sf::Sound> levelCompleteSound;
    if (hasLevelCompleteSound) {
        levelCompleteSound.emplace(levelCompleteBuffer);
    }

    // ============================================================
    // 3. CHARGEMENT ASSETS
    // ============================================================
    sf::Font font;
    if (!font.openFromFile("Assets/font.ttf")) {
        std::cerr << "Failed to load font\n"; return -1;
    }

    sf::Texture run1Texture, run2Texture;
    if (!run1Texture.loadFromFile("Assets/run1.png")) { std::cerr << "Failed run1\n"; return -1; }
    if (!run2Texture.loadFromFile("Assets/run2.png")) { std::cerr << "Failed run2\n"; return -1; }

    // Backgrounds par niveau
    sf::Texture bg1Texture, bg2Texture, bg3Texture;
    if (!bg1Texture.loadFromFile("Assets/Background.png")) { std::cerr << "Failed background\n"; return -1; }
    if (!bg2Texture.loadFromFile("Assets/bg2.png")) { 
        std::cerr << "Warning: bg2.png not found, using default\n"; 
        bg2Texture = bg1Texture; 
    }
    if (!bg3Texture.loadFromFile("Assets/bg3.png")) { 
        std::cerr << "Warning: bg3.png not found, using default\n"; 
        bg3Texture = bg1Texture; 
    }
    
    sf::Sprite gameBg1(bg1Texture), gameBg2(bg1Texture);
    gameBg1.setScale({800.f / bg1Texture.getSize().x, 600.f / bg1Texture.getSize().y});
    gameBg2.setScale({800.f / bg1Texture.getSize().x, 600.f / bg1Texture.getSize().y});
    gameBg1.setPosition({0.f, 0.f});
    gameBg2.setPosition({800.f, 0.f});
    float gameBgScrollX     = 0.f;
    float gameBgScrollSpeed = 150.f;

    // Background menu
    sf::Texture menuBgTexture;
    if (!menuBgTexture.loadFromFile("Assets/menu_bg.png")) { std::cerr << "Failed menu_bg\n"; return -1; }
    sf::Sprite menuBg1(menuBgTexture), menuBg2(menuBgTexture);
    menuBg1.setScale({800.f / menuBgTexture.getSize().x, 600.f / menuBgTexture.getSize().y});
    menuBg2.setScale({800.f / menuBgTexture.getSize().x, 600.f / menuBgTexture.getSize().y});
    menuBg1.setPosition({0.f, 0.f});
    menuBg2.setPosition({800.f, 0.f});
    float bgScrollX     = 0.f;
    float bgScrollSpeed = 40.f;

    
    // Textures
    sf::Texture sol1Texture, sol2Texture;
    if (!sol1Texture.loadFromFile("Assets/sol1.png")) { std::cerr << "Failed sol1\n"; return -1; }
    if (!sol2Texture.loadFromFile("Assets/sol2.png")) { std::cerr << "Failed sol2\n"; return -1; }

    sf::Texture heartTexture;
    if (!heartTexture.loadFromFile("Assets/heart_pixel.png")) { std::cerr << "Failed heart\n"; return -1; }

    sf::Texture enemyTexture, coinTexture;
    bool hasEnemy = enemyTexture.loadFromFile("Assets/player2.png");
    bool hasCoin  = coinTexture.loadFromFile("Assets/coin.png");
    
    // Texture secrète
    sf::Texture secretCoinTexture;
    bool hasSecretCoin = secretCoinTexture.loadFromFile("Assets/secret_coin.png");
    if (!hasSecretCoin) {
        std::cout << "Secret coin texture not found, will create placeholder\n";
    }
    
    // Texture animal pour cutscene
    sf::Texture animalTexture;
    bool hasAnimal = animalTexture.loadFromFile("Assets/animal.png");

    // Logo
    sf::Texture logoTexture;
    bool hasLogo = logoTexture.loadFromFile("Assets/logo.png");
    std::optional<sf::Sprite> logoSprite;
    float logoAlpha = 0.f;        // pour fade-in intro
    float introTimer = 0.f;       // durée intro
    bool introDone = false;

    if (hasLogo) {
        logoSprite.emplace(logoTexture);
        // Scale pour tenir en 300px de large max, centré
        float scale = std::min(500.f / logoTexture.getSize().x, 200.f / logoTexture.getSize().y);
        logoSprite->setScale({scale, scale});
        float w = logoTexture.getSize().x * scale;
        logoSprite->setPosition({(800.f - w) / 2.f, 40.f});
        // Icône fenêtre
        window.setIcon(logoTexture.getSize(), logoTexture.copyToImage().getPixelsPtr());
    }
    // ============================================================
    // 4. BOUTONS MENU
    // ============================================================
    sf::RectangleShape boxPlay({220.f, 60.f});
    boxPlay.setPosition({290.f, 240.f});
    boxPlay.setFillColor(sf::Color(0, 170, 255, 130));
    boxPlay.setOutlineThickness(2.f);
    boxPlay.setOutlineColor(sf::Color(0, 170, 255, 180));

    sf::RectangleShape boxAbout({220.f, 60.f});
    boxAbout.setPosition({290.f, 330.f});
    boxAbout.setFillColor(sf::Color(0, 170, 255, 130));
    boxAbout.setOutlineThickness(2.f);
    boxAbout.setOutlineColor(sf::Color(0, 170, 255, 180));

    sf::RectangleShape boxQuit({220.f, 60.f});
    boxQuit.setPosition({290.f, 420.f});
    boxQuit.setFillColor(sf::Color(0, 170, 255, 130));
    boxQuit.setOutlineThickness(2.f);
    boxQuit.setOutlineColor(sf::Color(0, 170, 255, 180));

    sf::Text btnPlay(font,  "Play",  36);
    sf::Text btnAbout(font, "About", 36);
    sf::Text btnQuit(font,  "Quit",  36);
    btnPlay.setFillColor(sf::Color(176, 255, 255));   
    btnPlay.setOutlineColor(sf::Color(10,30,80));  
    btnPlay.setOutlineThickness(1.f);  
    btnPlay.setPosition({360.f,252.f});
    btnAbout.setFillColor(sf::Color(176, 255, 255));  
    btnAbout.setOutlineColor(sf::Color(10,30,80)); 
    btnAbout.setOutlineThickness(1.f); 
    btnAbout.setPosition({350.f,342.f});
    btnQuit.setFillColor(sf::Color(176, 255, 255));   
    btnQuit.setOutlineColor(sf::Color(10,30,80));  
    btnQuit.setOutlineThickness(1.f);  
    btnQuit.setPosition({360.f,432.f});

    // ============================================================
    // 5. PAGE ABOUT
    // ============================================================
    sf::Text aboutTitle(font, "About", 48);
    aboutTitle.setFillColor(sf::Color(220, 180, 255));
    aboutTitle.setOutlineColor(sf::Color::Black);
    aboutTitle.setOutlineThickness(2.f);
    aboutTitle.setPosition({330.f, 40.f});

    sf::RectangleShape boxAboutBg({640.f, 400.f});
    boxAboutBg.setPosition({80.f, 110.f});
    boxAboutBg.setFillColor(sf::Color(10, 10, 30, 210));
    boxAboutBg.setOutlineThickness(2.f);
    boxAboutBg.setOutlineColor(sf::Color(100, 100, 200));

    sf::Text aboutText(font,
        "--- MISSION ---\n"
        "Collecte toutes les pieces pour passer au niveau suivant!\n\n"
        "> CONTROLES\n"
        "  [Right]  Avancer\n"
        "  [Left]   Reculer\n"
        "  [Up/Space] Sauter (double saut)\n"
        "  [Z]      Tirer\n\n"
        "--- REGLES ---\n"
        "Evite les ennemis et obstacles!\n"
        "3 vies — collecte toutes les pieces pour gagner.",
        20);
    aboutText.setFillColor(sf::Color(200, 200, 255));
    aboutText.setPosition({100.f, 125.f});

    sf::RectangleShape boxBack({160.f, 45.f});
    boxBack.setPosition({25.f, 528.f});
    boxBack.setFillColor(sf::Color(10, 10, 30, 210));
    boxBack.setOutlineThickness(2.f);
    boxBack.setOutlineColor(sf::Color(100, 100, 200));

    sf::Text btnBack(font, "<- Back", 28);
    btnBack.setFillColor(sf::Color(255, 180, 180));
    btnBack.setPosition({32.f, 534.f});

    // ============================================================
    // 6. HUD
    // ============================================================
    sf::RectangleShape timerBox({180.f, 45.f});
    timerBox.setPosition({310.f, 15.f});
    timerBox.setFillColor(sf::Color(20, 25, 45, 230));
    timerBox.setOutlineThickness(3.f);
    timerBox.setOutlineColor(sf::Color(0, 180, 255));

    sf::Text labelTime(font, "REMAINING", 14);
    labelTime.setPosition({310.f, 0.f});
    labelTime.setFillColor(sf::Color(0, 180, 255));

    sf::Text timerText(font, "", 32);
    timerText.setFillColor(sf::Color::White);
    timerText.setOutlineColor(sf::Color::Black);
    timerText.setOutlineThickness(2.f);
    timerText.setPosition({335.f, 18.f});

    sf::RectangleShape timerBarBG({200.f, 15.f});
    timerBarBG.setPosition({300.f, 65.f});
    timerBarBG.setFillColor(sf::Color(50, 50, 50, 150));
    timerBarBG.setOutlineThickness(2.f);
    timerBarBG.setOutlineColor(sf::Color::White);

    sf::RectangleShape timerBarFill({200.f, 15.f});
    timerBarFill.setPosition({300.f, 65.f});
    timerBarFill.setFillColor(sf::Color(0, 150, 255));

    std::vector<sf::Sprite> hearts;
    for (int i = 0; i < 3; i++) {
        sf::Sprite heart(heartTexture);
        heart.setScale({0.5f, 0.5f});
        heart.setPosition({15.f + i * 40.f, 15.f});
        hearts.push_back(heart);
    }

    sf::Text scoreText(font, "Score: 0", 20);
    scoreText.setFillColor(sf::Color(255, 215, 60));
    scoreText.setOutlineColor(sf::Color::Black);
    scoreText.setOutlineThickness(1.5f);
    scoreText.setPosition({10.f, 560.f});

    sf::Text coinsText(font, "Pieces: 0/0", 20);
    coinsText.setFillColor(sf::Color(255, 200, 50));
    coinsText.setOutlineColor(sf::Color::Black);
    coinsText.setOutlineThickness(1.5f);
    coinsText.setPosition({600.f, 560.f});

    sf::Text levelText(font, "Niveau 1", 20);
    levelText.setFillColor(sf::Color(120, 190, 255));
    levelText.setOutlineColor(sf::Color::Black);
    levelText.setOutlineThickness(1.5f);
    levelText.setPosition({680.f, 10.f});

    // ============================================================
    // 7. GAME OVER SCREEN
    // ============================================================
    GameOverScreen gameOverScreen;
    gameOverScreen.loadFont("Assets/font.ttf");

    // ============================================================
    // 8. ENTITÉS
    // ============================================================
    Player player(run1Texture, run2Texture, sounds);

    std::vector<Bullet> bullets(8);
    float shootCooldown = 0.f;

    // ============================================================
    // 9. PLATEFORMES
    // ============================================================
    PlatformManager platformManager;
    platformManager.generateLevel(1);

    // ============================================================
    // 10. NIVEAU
    // ============================================================
    int currentLevelNum = 1;
    Level currentLevel;
    
    // Objectifs de pièces par niveau
    int targetCoinsForLevel[4] = {0, 20, 30, 40};
    
    // Secret coin
    std::optional<SecretCollectible> secretCoin;
    bool secretCoinSpawned = false;
    bool secretCoinCollected = false;

    auto startLevel = [&](int n) {
        currentLevelNum = n;
        platformManager.generateLevel(n);
        
        LevelConfig config = LevelFactory::getLevel(n);
        config.coinCount = targetCoinsForLevel[n];
        config.completionReward.bonusScore = 100 * n;
        config.completionReward.bonusLives = (n == 1) ? 1 : 0;
        config.completionReward.name = (n == 1) ? "Extra Life!" : "Bonus Points!";
        config.completionReward.description = (n == 1) ? "+1 life" : "+" + std::to_string(100 * n) + " points";
        
        if (hasCoin) {
            currentLevel.load(config, coinTexture);
        }
        
        // Changer background selon niveau
        sf::Texture* bgTex = &bg1Texture;
        if (n == 1) bgTex = &bg1Texture;
        else if (n == 2) bgTex = &bg3Texture;
        else if (n == 3) bgTex = &bg2Texture;
        
        gameBg1.setTexture(*bgTex);
        gameBg2.setTexture(*bgTex);
        gameBg1.setScale({800.f / bgTex->getSize().x, 600.f / bgTex->getSize().y});
        gameBg2.setScale({800.f / bgTex->getSize().x, 600.f / bgTex->getSize().y});
        gameBg1.setPosition({0.f, 0.f});
        gameBg2.setPosition({800.f, 0.f});
        gameBgScrollX = 0.f;
        
        secretCoinSpawned = false;
        secretCoinCollected = false;
        
        std::cout << "Level " << n << " started - need " << targetCoinsForLevel[n] << " coins" << std::endl;
    };

    // ============================================================
    // 11. OBSTACLES RUNNER
    // ============================================================
    std::vector<ObstacleRunner> runners;
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int>    distType(0, 1);
    std::uniform_real_distribution<float> distDelay(1.5f, 3.5f);
    float spawnTimer = 0.f;
    float spawnDelay = 2.f;
    float groundY    = 460.f;

    // ============================================================
    // 12. TRANSITION ENTRE NIVEAUX
    // ============================================================
    struct TransitionEffect {
        float alpha = 0.f;
        float timer = 0.f;
        bool active = false;
        bool fadingIn = true;
        sf::RectangleShape overlay;
        std::vector<CelebrationParticle> particles;
        
        TransitionEffect() {
            overlay.setSize({800.f, 600.f});
            overlay.setPosition({0.f, 0.f});
            overlay.setFillColor({0, 0, 0, 0});
        }
        
        void start() {
            active = true;
            fadingIn = true;
            alpha = 0.f;
            timer = 0.f;
            particles.clear();
            
            // Créer particules de célébration
            for (int i = 0; i < 100; i++) {
                CelebrationParticle p;
                p.shape.setRadius(2.f + (rand() % 5));
                p.shape.setFillColor({
                    static_cast<uint8_t>(60 + rand() % 196),
                    static_cast<uint8_t>(100 + rand() % 156),
                    255, 200
                });                p.shape.setPosition({static_cast<float>(rand() % 800), static_cast<float>(rand() % 600)});
                p.velocity = {static_cast<float>(rand() % 200 - 100), static_cast<float>(rand() % 200 - 100)};
                p.life = 1.f;
                particles.push_back(p);
            }
        }
        
        void update(float dt) {
            if (!active) return;
            
            timer += dt;
            
            if (fadingIn) {
                alpha += dt * 300.f;
                if (alpha >= 180.f) {
                    alpha = 180.f;
                    fadingIn = false;
                }
            } else {
                alpha -= dt * 200.f;
                if (alpha <= 0.f) {
                    alpha = 0.f;
                    active = false;
                }
            }
            
            overlay.setFillColor({0, 0, 0, static_cast<uint8_t>(alpha)});
            
            // Mettre à jour particules
            for (auto& p : particles) {
                p.shape.move(p.velocity * dt);
                p.life -= dt * 0.5f;
                auto c = p.shape.getFillColor();
                p.shape.setFillColor({c.r, c.g, c.b, static_cast<uint8_t>(255 * p.life)});
            }
            
            particles.erase(std::remove_if(particles.begin(), particles.end(),
                [](const CelebrationParticle& p) { return p.life <= 0.f; }), particles.end());
        }
        
        void draw(sf::RenderWindow& win) {
            if (!active) return;
            for (auto& p : particles) win.draw(p.shape);
            win.draw(overlay);
        }
        
        bool isComplete() const { return !active && timer > 0.5f; }
    };
    
    TransitionEffect levelTransition;
    
    // Texte de transition
    sf::Text transitionText(font, "LEVEL COMPLETE!", 48);
    transitionText.setFillColor(sf::Color(100, 220, 255));
    transitionText.setOutlineColor(sf::Color::Black);
    transitionText.setOutlineThickness(2.f);
    auto tb = transitionText.getLocalBounds();
    transitionText.setOrigin({tb.position.x + tb.size.x / 2.f, tb.position.y + tb.size.y / 2.f});
    transitionText.setPosition({400.f, 250.f});
    
    sf::Text transitionSubText(font, "", 24);
    transitionSubText.setFillColor(sf::Color(200, 200, 255));
    auto tsb = transitionSubText.getLocalBounds();
    transitionSubText.setOrigin({tsb.position.x + tsb.size.x / 2.f, 0.f});
    transitionSubText.setPosition({400.f, 320.f});

    // ============================================================
    // 13. CUTSCENE DE FIN
    // ============================================================
    bool cutsceneActive = false;
    float cutsceneTimer = 0.f;
    float cutsceneAlpha = 0.f;
    float playerX = 50.f, animalX = 800.f;
    float playerY = 450.f, animalY = 450.f;
    int dialogueIndex = 0;
    float dialogueTimer = 0.f;
    std::vector<std::string> dialogues = {
        "Where are you, little one?",
        "I've been searching everywhere...",
        "There you are!",
        "I finally found you!",
        "Let's go home together."
    };
    sf::Text dialogueText(font, "", 24);
    dialogueText.setFillColor(sf::Color(255, 255, 200));
    dialogueText.setOutlineColor(sf::Color::Black);
    dialogueText.setOutlineThickness(1.f);
    
    sf::RectangleShape cutscenePanel({700.f, 100.f});
    cutscenePanel.setPosition({50.f, 450.f});
    cutscenePanel.setFillColor({0, 0, 0, 200});
    cutscenePanel.setOutlineThickness(2.f);
    cutscenePanel.setOutlineColor({100, 200, 255, 150});
    
    // Création des sprites pour cutscene
    std::optional<sf::Sprite> animalSprite;
    sf::Sprite playerCutsceneSprite(run1Texture);
    playerCutsceneSprite.setScale({0.6f, 0.6f});
    
if (animalSprite.has_value()) {
    animalSprite->setTexture(animalTexture);
    animalSprite->setScale({0.5f, 0.5f});
}

    // ============================================================
    // 14. VARIABLES DE JEU
    // ============================================================
    float pulseTimer    = 0.f;
    float gameTimer     = 60.f;
    sf::Clock clock;


    GameState gameState = hasLogo ? GameState::Intro : GameState::Menu;

    // ============================================================
    // 15. GAME LOOP
    // ============================================================
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        if (dt > 0.05f) dt = 0.05f;
        pulseTimer += dt;

        // --------------------------------------------------------
        // EVENTS
        // --------------------------------------------------------
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
                sf::Vector2f mouse = {(float)click->position.x, (float)click->position.y};

                if (gameState == GameState::Menu) {
                    if (boxPlay.getGlobalBounds().contains(mouse)) {
                        player.reset();
                        for (auto& b : bullets) b.deactivate();
                        runners.clear();
                        spawnTimer = 0.f;
                        gameTimer  = 60.f;
                        sounds.stopMenuMusic();
                        startLevel(1);
                        gameState = GameState::Playing;
                    }
                    if (boxAbout.getGlobalBounds().contains(mouse))
                        gameState = GameState::About;
                    if (boxQuit.getGlobalBounds().contains(mouse))
                        window.close();
                }

                if (gameState == GameState::About) {
                    if (boxBack.getGlobalBounds().contains(mouse))
                        gameState = GameState::Menu;
                }
            }

            if (gameState == GameState::GameOver) {
                gameOverScreen.handleEvent(*event, window);

                if (gameOverScreen.wantsNext()) {
                    startLevel(currentLevelNum + 1);
                    player.reset();
                    runners.clear();
                    spawnTimer = 0.f;
                    gameTimer  = 60.f;
                    gameState  = GameState::Playing;
                }
                else if (gameOverScreen.wantsRestart()) {
                    if (hasCoin) currentLevel.reset(coinTexture);
                    player.reset();
                    runners.clear();
                    spawnTimer = 0.f;
                   
                    gameState  = GameState::Playing;
                }
                else if (gameOverScreen.wantsMenu()) {
                    player.reset();
                    runners.clear();
                    gameTimer = 90.f;
                    sounds.playMenuMusic();
                    gameState = GameState::Menu;
                }
            }
            
            // Skip cutscene
            if (cutsceneActive && (event->is<sf::Event::KeyPressed>() || event->is<sf::Event::MouseButtonPressed>())) {
                cutsceneActive = false;
                gameOverScreen.setup(GameOverMode::Victory, player.getScore(),
                    currentLevelNum, targetCoinsForLevel[currentLevelNum]);
                gameState = GameState::GameOver;
                if (hasVictorySound && victorySound.has_value()) victorySound->play();
            }
            
            // Skip transition
            if (gameState == GameState::LevelComplete && (event->is<sf::Event::KeyPressed>() || event->is<sf::Event::MouseButtonPressed>())) {
                gameState = GameState::Playing;
                levelTransition.active = false;
            }

            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape && gameState == GameState::Playing) {
                    sounds.playMenuMusic();
                    gameState = GameState::Menu;
                }
            }
        }

        // --------------------------------------------------------
        // UPDATE
        // --------------------------------------------------------
        
        if (gameState == GameState::Intro) {
        introTimer += dt;
        // Fade in 0→1s, hold 1→2s, fade out 2→3s
        if (introTimer < 1.f)       logoAlpha = introTimer * 255.f;
        else if (introTimer < 2.f)  logoAlpha = 255.f;
        else if (introTimer < 3.f)  logoAlpha = (3.f - introTimer) * 255.f;
        else { introDone = true; gameState = GameState::Menu; }

        if (logoSprite.has_value())
            logoSprite->setColor({255, 255, 255, static_cast<uint8_t>(logoAlpha)});
    }

        // Scroll background menu
        if (gameState == GameState::Menu || gameState == GameState::About) {
            bgScrollX -= bgScrollSpeed * dt;
            if (bgScrollX <= -800.f) bgScrollX = 0.f;
            menuBg1.setPosition({bgScrollX, 0.f});
            menuBg2.setPosition({bgScrollX + 800.f, 0.f});
            if (!sounds.isMenuPlaying()) sounds.playMenuMusic();
        }

        // Pulse boutons menu
        if (gameState == GameState::Menu) {
            boxPlay.setOutlineThickness(2.f + 1.f * std::sin(pulseTimer * 2.f));
            boxAbout.setOutlineThickness(2.f + 1.f * std::sin(pulseTimer * 2.f + 1.f));
            boxQuit.setOutlineThickness(2.f + 1.f * std::sin(pulseTimer * 2.f + 2.f));
        }

        // --- LOGIQUE JEU ---
        if (gameState == GameState::Playing) {

            // Mise à jour plateformes
            platformManager.update(dt, gameBgScrollSpeed);
            
            // Joueur
            player.handleInput(dt, platformManager.getPlatforms());

            if (player.getState() == PlayerState::Dead) {
                sounds.playMenuMusic();
                gameOverScreen.setup(GameOverMode::Defeat,
                    player.getScore(), currentLevelNum,
                    hasCoin ? currentLevel.getCoinsCollected() : 0);
                gameState = GameState::GameOver;
            }

            // Timer
            gameTimer -= dt;
            if (gameTimer < 0.f) gameTimer = 0.f;

            float timerRatio = gameTimer / 90.f;
            timerBarFill.setSize({200.f * timerRatio, 15.f});

            if (gameTimer <= 10.f) {
                timerBarFill.setFillColor(sf::Color(255, 50, 50));
                if (std::sin(pulseTimer * 10.f) > 0)
                    timerBarFill.setFillColor(sf::Color(255, 150, 150));
                float flash = std::abs(std::sin(pulseTimer * 10.f));
                timerText.setFillColor(flash > 0.5f ? sf::Color::Red : sf::Color::White);
                float shake = (float)(std::rand() % 5) - 2.f;
                timerText.setPosition({335.f + shake, 18.f + shake});
                timerBox.setOutlineColor(sf::Color::Red);
            } else {
                timerBarFill.setFillColor(sf::Color(0, 150, 255));
                timerText.setFillColor(sf::Color::White);
                timerText.setPosition({335.f, 18.f});
                timerBox.setOutlineColor(sf::Color(0, 180, 255));
            }

            if (gameTimer <= 0.f) {
                sounds.playMenuMusic();
                gameOverScreen.setup(GameOverMode::Defeat,
                    player.getScore(), currentLevelNum,
                    hasCoin ? currentLevel.getCoinsCollected() : 0);
                gameState = GameState::GameOver;
            }

            std::ostringstream ss;
            int secs = (int)gameTimer;
            ss << "TIME  " << (secs < 10 ? "0" : "") << secs;
            timerText.setString(ss.str());

            for (int i = 0; i < 3; i++)
                hearts[i].setColor(i < player.getLives()
                    ? sf::Color::White
                    : sf::Color(50, 50, 50, 150));

            // Fond défilant
            gameBgScrollX -= gameBgScrollSpeed * dt;
            if (gameBgScrollX <= -800.f) gameBgScrollX = 0.f;
            gameBg1.setPosition({gameBgScrollX, 0.f});
            gameBg2.setPosition({gameBgScrollX + 800.f, 0.f});

            // Tir
            shootCooldown -= dt;
            if (shootCooldown <= 0.f && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z)) {
                for (auto& b : bullets) {
                    if (!b.isActive()) {
                        sf::Vector2f from = player.getPosition();
                        from.x += 30.f; from.y += 15.f;
                        b.shoot(from, {1.f, 0.f});
                        shootCooldown = 0.35f;
                        break;
                    }
                }
            }
            for (auto& b : bullets) b.update(dt);

            // Spawn runners
            spawnTimer += dt;
            if (spawnTimer >= spawnDelay) {
                spawnTimer = 0.f;
                sf::Texture& chosen = (distType(rng) == 0) ? sol1Texture : sol2Texture;
                runners.emplace_back(chosen, 820.f, groundY);
                spawnDelay = distDelay(rng);
            }
            for (auto& r : runners) r.update(dt);
            runners.erase(
                std::remove_if(runners.begin(), runners.end(),
                    [](const ObstacleRunner& r){ return r.isOffScreen(); }),
                runners.end());

            // Collision runners
            for (auto& r : runners) {
                if (player.getBounds().findIntersection(r.getBounds())) {
                    player.takeHit();
                    if (player.getState() == PlayerState::Dead) {
                        sounds.playMenuMusic();
                        gameOverScreen.setup(GameOverMode::Defeat,
                            player.getScore(), currentLevelNum,
                            hasCoin ? currentLevel.getCoinsCollected() : 0);
                        gameState = GameState::GameOver;
                    }
                    runners.clear();
                    spawnTimer = 0.f;
                    break;
                }
            }

            // Système niveau
            if (hasCoin) {
                currentLevel.updateWithPlatforms(dt, gameBgScrollSpeed, platformManager.getPlatforms());

                // Collecte pièces
                for (auto& coin : currentLevel.getCoins()) {
                    if (!coin.isCollected() && coin.getBounds().findIntersection(player.getBounds())) {
                        coin.collect();
                        player.addScore(50);
                        sounds.playCoinSound();
                    }
                }
                
                // Secret coin - apparaît quand presque fini niveau 3
                if (currentLevelNum == 3 && !secretCoinSpawned && 
                    currentLevel.getCoinsCollected() >= targetCoinsForLevel[3] - 2) {
                    if (hasSecretCoin) {
                        secretCoin.emplace(secretCoinTexture, sf::Vector2f{750.f, 440.f});
                        secretCoinSpawned = true;
                        std::cout << "Secret coin appeared!" << std::endl;
                    }
                }
                
                // Collecte secret coin
                if (secretCoinSpawned && !secretCoinCollected && secretCoin.has_value()) {
                    secretCoin->update(dt, gameBgScrollSpeed);
                    if (secretCoin->getBounds().findIntersection(player.getBounds())) {
                        secretCoin->collect();
                        secretCoinCollected = true;
                        player.addScore(500);
                        std::cout << "SECRET COIN COLLECTED! +500 points!" << std::endl;
                        sounds.playCoinSound();
                    }
                }

                // Niveau terminé ?
                if (currentLevel.isComplete()) {
                    if (hasLevelCompleteSound && levelCompleteSound.has_value()) levelCompleteSound->play();
                    
                    if (currentLevelNum >= 3) {
                        // Lancer cutscene de fin
                        cutsceneActive = true;
                        cutsceneTimer = 0.f;
                        cutsceneAlpha = 0.f;
                        dialogueIndex = 0;
                        dialogueTimer = 0.f;
                        playerX = 50.f;
                        animalX = 800.f;
                        playerCutsceneSprite.setTexture(run1Texture);
                        playerCutsceneSprite.setPosition({playerX, playerY});
                        if (hasAnimal && animalSprite.has_value()) {
                            animalSprite->setPosition({animalX, animalY});
                        }   
                        dialogueText.setString(dialogues[0]);
                        auto db = dialogueText.getLocalBounds();
                        dialogueText.setOrigin({db.position.x + db.size.x / 2.f, 0.f});
                        dialogueText.setPosition({400.f, 470.f});
                        gameState = GameState::Cutscene;
                    } else {
                        // Transition vers niveau suivant
                        levelTransition.start();
                        transitionSubText.setString("Next level: " + std::to_string(currentLevelNum + 1));
                        auto tsb2 = transitionSubText.getLocalBounds();
                        transitionSubText.setOrigin({tsb2.position.x + tsb2.size.x / 2.f, 0.f});
                        gameState = GameState::LevelComplete;
                    }
                    
                    const auto& r = currentLevel.getReward();
                    player.addScore(r.bonusScore);
                }

                int collected = currentLevel.getCoinsCollected();
                int total     = currentLevel.getTargetCoins();
                coinsText.setString("Pieces: " + std::to_string(collected) + "/" + std::to_string(total));
                scoreText.setString("Score: " + std::to_string(player.getScore()));
                levelText.setString("Niveau " + std::to_string(currentLevelNum));
            }

            gameOverScreen.update(dt);
        }
        
        // --- TRANSITION LEVEL ---
        if (gameState == GameState::LevelComplete) {
            levelTransition.update(dt);
            if (levelTransition.isComplete()) {
                startLevel(currentLevelNum + 1);
                player.reset();
                runners.clear();
                spawnTimer = 0.f;
                gameTimer = 90.f;
                gameState = GameState::Playing;
            }
        }
        
        // --- CUTSCENE DE FIN ---
        if (cutsceneActive) {
            cutsceneTimer += dt;
            dialogueTimer += dt;
            
            // Animation fade in/out
            if (cutsceneTimer < 1.f) {
                cutsceneAlpha = (cutsceneTimer / 1.f) * 255.f;
            }
            
            // Changement de dialogue
            if (dialogueTimer > 2.5f && dialogueIndex < (int)dialogues.size() - 1) {
                dialogueTimer = 0.f;
                dialogueIndex++;
                dialogueText.setString(dialogues[dialogueIndex]);
                auto db = dialogueText.getLocalBounds();
                dialogueText.setOrigin({db.position.x + db.size.x / 2.f, 0.f});
                dialogueText.setPosition({400.f, 470.f});
            }
            
            // Animation de course du joueur
            if (cutsceneTimer < 3.f) {
                playerX += 200.f * dt;
                if (playerX > 400.f) playerX = 400.f;
                playerCutsceneSprite.setPosition({playerX, playerY + std::sin(cutsceneTimer * 20.f) * 3.f});
            }
            
            // Animal court vers le joueur
            if (cutsceneTimer > 2.f && cutsceneTimer < 4.f) {
                animalX -= 300.f * dt;
                if (animalX < playerX + 60.f) animalX = playerX + 60.f;
                if (hasAnimal && animalSprite.has_value()) {
                animalSprite->setPosition({animalX, animalY + std::sin(cutsceneTimer * 15.f) * 5.f});
            }
            }
            
            // Célébration finale - sauts ensemble
            if (cutsceneTimer > 3.5f) {
                float jump = std::abs(std::sin(cutsceneTimer * 10.f)) * 25.f;
                playerCutsceneSprite.setPosition({playerX, playerY - jump});
                if (hasAnimal && animalSprite.has_value()) {
                    animalSprite->setPosition({animalX, animalY - jump});
                }
            }
            
            // Fin de cutscene après 6 secondes
            if (cutsceneTimer > 6.f) {
                cutsceneActive = false;
                if (hasVictorySound && victorySound.has_value()) victorySound->play();
                gameOverScreen.setup(GameOverMode::Victory, player.getScore(),
                    currentLevelNum, targetCoinsForLevel[currentLevelNum]);
                gameState = GameState::GameOver;
            }
        }

        if (gameState == GameState::GameOver)
            gameOverScreen.update(dt);

        // --------------------------------------------------------
        // RENDER
        // --------------------------------------------------------
           window.clear(sf::Color(10, 10, 30));
            if (gameState == GameState::Intro) {
                if (logoSprite.has_value()) window.draw(*logoSprite);

            } else if (gameState == GameState::Menu) {
            window.draw(menuBg1);
            window.draw(menuBg2);
            window.draw(boxPlay);
            window.draw(boxAbout);
            window.draw(boxQuit);
            window.draw(btnPlay);
            window.draw(btnAbout);
            window.draw(btnQuit);
            // ✅ Logo en haut du menu (titleText déjà là, logo au-dessus)
            if (hasLogo && logoSprite.has_value()) {
                logoSprite->setColor({255, 255, 255, 255}); // pleine opacité dans le menu
                window.draw(*logoSprite);
            }
        } else if (gameState == GameState::About) {
            window.draw(menuBg1);
            window.draw(menuBg2);
            window.draw(boxAboutBg);
            window.draw(aboutTitle);
            window.draw(aboutText);
            window.draw(boxBack);
            window.draw(btnBack);

        } else if (gameState == GameState::Playing) {
            window.draw(gameBg1);
            window.draw(gameBg2);

            // Plateformes
            platformManager.draw(window);
            
            // Niveau
            if (hasCoin) {
                currentLevel.draw(window);
            }
            
            // Secret coin
            if (secretCoinSpawned && !secretCoinCollected && secretCoin.has_value()) {
                secretCoin->draw(window);
            }

            // Obstacles runner
            for (auto& r : runners) r.draw(window);

            // Bullets
            for (auto& b : bullets) b.draw(window);

            // Joueur
            player.draw(window);

            // HUD
            window.draw(timerBox);
            window.draw(labelTime);
            window.draw(timerText);
            window.draw(timerBarBG);
            window.draw(timerBarFill);
            for (auto& h : hearts) window.draw(h);
            if (hasCoin) {
                window.draw(scoreText);
                window.draw(coinsText);
                window.draw(levelText);
            }

        } else if (gameState == GameState::LevelComplete) {
            // Afficher le jeu en arrière-plan
            window.draw(gameBg1);
            window.draw(gameBg2);
            platformManager.draw(window);
            if (hasCoin) currentLevel.draw(window);
            for (auto& r : runners) r.draw(window);
            player.draw(window);
            
            // Transition par-dessus
            levelTransition.draw(window);
            window.draw(transitionText);
            window.draw(transitionSubText);
            
        } else if (gameState == GameState::Cutscene) {
            // Fond sombre
            sf::RectangleShape darkBg({800.f, 600.f});
            darkBg.setFillColor({20, 20, 40});
            window.draw(darkBg);
            
            // Sol
            sf::RectangleShape ground({800.f, 100.f});
            ground.setPosition({0.f, 500.f});
            ground.setFillColor({60, 80, 40});
            window.draw(ground);
            
            // Lune/étoiles
            sf::CircleShape moon(40.f);
            moon.setPosition({650.f, 60.f});
            moon.setFillColor({220, 220, 180});
            window.draw(moon);
            
            // Personnages
            window.draw(playerCutsceneSprite);
            if (hasAnimal && animalSprite.has_value()) {
                window.draw(*animalSprite);
            }

            // Dialogue
            window.draw(cutscenePanel);
            window.draw(dialogueText);
            
            // Overlay fade
            if (cutsceneTimer < 1.f) {
                sf::RectangleShape fadeOverlay({800.f, 600.f});
                fadeOverlay.setFillColor({0, 0, 0, static_cast<uint8_t>(255 - cutsceneAlpha)});
                window.draw(fadeOverlay);
            }
            
        } else if (gameState == GameState::GameOver) {
            window.draw(gameBg1);
            window.draw(gameBg2);
            if (hasCoin) currentLevel.draw(window);
            for (auto& r : runners) r.draw(window);
            player.draw(window);

            gameOverScreen.draw(window);
        }

        window.display();
    }

    return 0;
}