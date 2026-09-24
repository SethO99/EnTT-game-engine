#pragma once
#include <entt/entt.hpp>
#include <SFML/Graphics.hpp>
class RenderSystem {
public:
    void update(entt::registry& registry, sf::RenderWindow& window);
};