#pragma once
#include <SFML/System/Vector2.hpp>
#include <cmath>

inline sf::Vector2f normalizedVector(sf::Vector2f v) {
    float m = std::sqrt(v.x * v.x + v.y * v.y);
    if (m == 0.f) return {0.f, 0.f};
    return {v.x / m, v.y / m};
}