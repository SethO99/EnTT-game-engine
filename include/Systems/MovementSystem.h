#pragma once
#include <entt/entt.hpp>
#include "Components.h"

class MovementSystem {
public:
	void update(entt::registry& registry,float dt);
};
