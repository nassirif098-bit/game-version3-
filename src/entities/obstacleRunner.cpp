#include "ObstacleRunner.hpp"

ObstacleRunner::ObstacleRunner(sf::Texture& texture, float x, float y)
    : sprite(texture) 
{
    // Ajustement de la taille de l'ennemi (ton image de monstre bleu)
    sprite.setScale({0.2f, 0.2f}); 

    // Positionnement initial
    // On utilise 'y' pour pouvoir varier la hauteur si besoin
    sprite.setPosition({x, y}); 
}

void ObstacleRunner::update(float dt) {
    // Déplacement constant vers la gauche
    sprite.move({-speed * dt, 0.f});
}

void ObstacleRunner::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

bool ObstacleRunner::isOffScreen() const {
    // Vérifie si le bord droit du sprite est sorti de l'écran (x < 0)
    return sprite.getPosition().x + sprite.getGlobalBounds().size.x < 0.f;}

sf::FloatRect ObstacleRunner::getBounds() const {
    // Utile pour la détection de collision avec le joueur
    return sprite.getGlobalBounds();
}