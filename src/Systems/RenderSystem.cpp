#include "Systems/RenderSystem.h"
#include "Components.h"
#include <SFML/Graphics.hpp>

void RenderSystem::update(entt::registry& registry, sf::RenderWindow& window) {  
	auto view = registry.view<CShapeRender,CTransform>();
		for (auto entity : view) {
			auto& transform = view.get<CTransform>(entity);
			auto& renderData = view.get<CShapeRender>(entity);
			sf::CircleShape shape(renderData.radius, renderData.pointCount);
			shape.setPosition(transform.position);
			shape.setFillColor(renderData.fillColor);
			window.draw(shape);

			
		}


	}	