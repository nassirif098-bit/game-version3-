#pragma once
#include <SFML/Audio.hpp>
#include <memory>

// ============================================================
//  SoundManager — gère tous les sons et la musique du jeu
// ============================================================
class SoundManager {
public:
    // Charge tous les fichiers audio depuis assets/sounds/
    // Retourne false si un fichier critique est manquant
    bool loadAll();

    // --- Sons du joueur ---
    void playRun();          // Lance le son de course en boucle
    void stopRun();          // Arrête progressivement (fade-out court)
    void fadeStopRun(float dt); // À appeler dans la boucle update pour fade
    bool isRunning() const;

    void playHurt();         // Son quand le joueur est blessé
    void playJump();         // Son de saut
    void playCoinSound();    // Son de collecte de pièce
    void playLevelUp();      // Fanfare de fin de niveau
    void playGameOver();     // Son de game over

    // --- Musique de menu ---
    void playMenuMusic();
    void stopMenuMusic();
    bool isMenuPlaying() const;

    // --- Musique en jeu ---
    void playGameMusic();
    void stopGameMusic();

private:
    // Buffers (données audio en mémoire)
    sf::SoundBuffer runBuffer;
    sf::SoundBuffer hurtBuffer;
    sf::SoundBuffer jumpBuffer;
    sf::SoundBuffer coinBuffer;
    sf::SoundBuffer levelUpBuffer;
    sf::SoundBuffer gameOverBuffer;

    // Sons (pointeurs initialisés après chargement des buffers)
    std::unique_ptr<sf::Sound> runSound;
    std::unique_ptr<sf::Sound> hurtSound;
    std::unique_ptr<sf::Sound> jumpSound;
    std::unique_ptr<sf::Sound> coinSound;
    std::unique_ptr<sf::Sound> levelUpSound;
    std::unique_ptr<sf::Sound> gameOverSound;

    // Musiques (streamées depuis fichier, pas chargées en RAM)
    sf::Music menuMusic;
    sf::Music gameMusic;

    // Fade-out du son de course
    float runFadeTimer    = 0.f;
    float runFadeDuration = 0.25f; // 250 ms de fade
    bool  isFadingRun     = false;
};
