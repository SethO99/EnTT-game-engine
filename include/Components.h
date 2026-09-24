#pragma once
#include <SFML/Graphics.hpp>

struct PlayerTag {};
struct EnemyTag {};
struct BulletTag {};

struct CTransform {
    sf::Vector2f position{ 0.0f, 0.0f };
    sf::Vector2f velocity{ 0.0f, 0.0f };
};

struct CCircleCollider {
    float radius = 10.0f;
};

struct CShapeRender {
    size_t pointCount = 3;
    float radius = 16.0f;
    sf::Color fillColor = sf::Color::White;
};

struct CLifetime {
    float remaining = 2.0f;
};
