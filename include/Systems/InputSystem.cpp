#include "InputSystem.h"
#include "Components.h"
#include <SFML/Window.hpp>
#include <cmath>

void InputSystem::update(entt::registry& registry) {
    auto view = registry.view<PlayerTag, CTransform>();

    for (auto entity : view) {
        auto& pTrans = view.get<CTransform>(entity);

        sf::Vector2f moveInput(0.f, 0.f);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) moveInput.y -= 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) moveInput.y += 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) moveInput.x -= 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) moveInput.x += 1.f;

        float inputLen = std::hypot(moveInput.x, moveInput.y);
        pTrans.velocity = (inputLen > 0.f) ? (moveInput / inputLen) * 220.0f : sf::Vector2f(0.f, 0.f);
    }
}