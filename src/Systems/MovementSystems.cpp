#include "Systems/MovementSystem.h"
#include "Components.h"
#include <SFML/System.hpp>



void MovementSystem::update(entt::registry& registry, float dt) {
	auto view = registry.view<CTransform>();
	for (auto entity : view) {
		auto& transform = view.get<CTransform>(entity);
		transform.position += transform.velocity * dt;

	}
}
