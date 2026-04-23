#include "SoundManager.hpp"
#include <iostream>

bool SoundManager::loadAll() {
    bool ok = true;

    auto loadBuf = [&](sf::SoundBuffer& buf, const std::string& path) -> bool {
        if (!buf.loadFromFile(path)) {
            std::cerr << "[SoundManager] Manquant (ignoré) : " << path << "\n";
            return false;
        }
        return true;
    };

    // Charge chaque son — échec non-bloquant (le jeu continue sans son)
    bool hasRun      = loadBuf(runBuffer,      "Assets/run.wav");
    bool hasHurt     = loadBuf(hurtBuffer,     "Assets/hurt.wav");
    bool hasJump     = loadBuf(jumpBuffer,     "Assets/jump.wav");
    bool hasCoin     = loadBuf(coinBuffer,     "Assets/coin.wav");
    bool hasLevelUp  = loadBuf(levelUpBuffer,  "Assets/levelup.wav");
    bool hasGameOver = loadBuf(gameOverBuffer, "Assets/gameover.wav");

    // Crée les sf::Sound seulement si le buffer a été chargé
    if (hasRun) {
        runSound = std::make_unique<sf::Sound>(runBuffer);
        runSound->setLooping(true);
        runSound->setVolume(60.f);
    }
    if (hasHurt) {
        hurtSound = std::make_unique<sf::Sound>(hurtBuffer);
        hurtSound->setVolume(80.f);
    }
    if (hasJump) {
        jumpSound = std::make_unique<sf::Sound>(jumpBuffer);
        jumpSound->setVolume(70.f);
    }
    if (hasCoin) {
        coinSound = std::make_unique<sf::Sound>(coinBuffer);
        coinSound->setVolume(90.f);
    }
    if (hasLevelUp) {
        levelUpSound = std::make_unique<sf::Sound>(levelUpBuffer);
    }
    if (hasGameOver) {
        gameOverSound = std::make_unique<sf::Sound>(gameOverBuffer);
    }

    // Musiques — chemins vers Assets/
    if (!menuMusic.openFromFile("Assets/menu_music.ogg"))
        std::cerr << "[SoundManager] menu_music.ogg manquant (ignoré)\n";
    else
        menuMusic.setLooping(true);

    if (!gameMusic.openFromFile("Assets/game_music.ogg"))
        std::cerr << "[SoundManager] game_music.ogg manquant (ignoré)\n";
    else {
        gameMusic.setLooping(true);
        gameMusic.setVolume(50.f);
    }

    return true; // Non-bloquant : retourne toujours true
}

void SoundManager::playRun() {
    if (!runSound) return;
    isFadingRun  = false;
    runFadeTimer = 0.f;
    runSound->setVolume(60.f);
    if (runSound->getStatus() != sf::Sound::Status::Playing)
        runSound->play();
}

void SoundManager::stopRun() {
    if (!runSound) return;
    if (runSound->getStatus() != sf::Sound::Status::Playing) return;
    isFadingRun  = true;
    runFadeTimer = 0.f;
}

void SoundManager::fadeStopRun(float dt) {
    if (!runSound || !isFadingRun) return;
    runFadeTimer += dt;
    float progress = runFadeTimer / runFadeDuration;
    if (progress >= 1.f) {
        runSound->stop();
        runSound->setVolume(60.f);
        isFadingRun  = false;
        runFadeTimer = 0.f;
    } else {
        runSound->setVolume(60.f * (1.f - progress));
    }
}

bool SoundManager::isRunning() const {
    if (!runSound) return false;
    return runSound->getStatus() == sf::Sound::Status::Playing && !isFadingRun;
}

void SoundManager::playHurt()     { if (hurtSound)     hurtSound->play(); }
void SoundManager::playJump()     { if (jumpSound)     jumpSound->play(); }
void SoundManager::playCoinSound(){ if (coinSound)     coinSound->play(); }
void SoundManager::playLevelUp()  { if (levelUpSound)  levelUpSound->play(); }
void SoundManager::playGameOver() { if (gameOverSound) gameOverSound->play(); }

void SoundManager::playMenuMusic() {
    if (menuMusic.getStatus() != sf::Music::Status::Playing)
        menuMusic.play();
}
void SoundManager::stopMenuMusic() { menuMusic.stop(); }
bool SoundManager::isMenuPlaying() const {
    return menuMusic.getStatus() == sf::Music::Status::Playing;
}
void SoundManager::playGameMusic() {
    gameMusic.setVolume(50.f);
    if (gameMusic.getStatus() != sf::Music::Status::Playing)
        gameMusic.play();
}
void SoundManager::stopGameMusic() { gameMusic.stop(); }
