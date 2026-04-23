// ============================================================
// FILE: SoundManager_coin.cpp  —  fixes:
//   1. #include manquants
//   2. coinSound est un unique_ptr → accès via ->
// ============================================================
#include "SoundManager.hpp"

void SoundManager::playCoinSound() {
    // ✅ coinSound est un unique_ptr<sf::Sound>, donc -> au lieu de .
    if (coinSound && coinSound->getStatus() != sf::Sound::Status::Playing) {
        coinSound->play();
    }
}
