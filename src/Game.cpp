#pragma once

#include <SFML/Graphics.hpp>
#include <entt/entt.hpp>

#include "Components.hpp"
#include "Systems/InputSystem.hpp"
#include "Systems/MovementSystem.hpp"
#include "Systems/SpawnerSystem.hpp"
#include "Systems/CollisionSystem.hpp"
#include "Systems/LifetimeSystem.hpp"
#include "Systems/RenderSystem.hpp"
Game::run() :
	//apply the game loop approach(catch up loop)
	//define fixed time step
		//we need to define how much a single logic update should take
		//assuming I want to run the game at 60fps each frame should update at 16.66ms
		//1000ms = 1second
		//1000/60 = 16.6666ms
	//Delta Time: The game measures the exact time passed since the last frame.
	//The Accumulator: The game adds this passed time into a temporary storage pool.
	//Fixed Steps: A while loop runs the Update() function over 
	// and over in fixed time slices until the stored time runs out.
	//Rendering: The game draws the screen only once after the updates finish

	//define fixed time step
	float time_step = 0.01666f;
	float lag = 0.0f;
	//make the player
	auto player = registry.create();

	// 2. Attach the data buckets (Position and Speed)
	registry.emplace<CTransform>(player, 100.0f, 100.0f);
	registry.emplace<CVelocity>(player, 5.0f, 5.0f);

	// 3. Attach the shape and immediately grab it by reference to paint it
	auto& shape = registry.emplace<CShape>(player);
	shape.circle.setRadius(50.0f);
	shape.circle.setFillColor(sf::Color::Green);
	MovementSystem movementSystem;
	RenderSystem renderSystem;
	while (m_window.isOpen()) {
		//dt is elapsed time
		//check for past time
		float dt = m_deltaClock.restart().asSeconds();
		//fill your lag bucket
		lag += dt;
		//record event
		processEvents();

			while (lag >= time_step) {
				update();
				movementSystem.update(registry);
				lag -= time_step;
			}
			//clear the old frame
			m_window.clear();
			//update new frame
			renderSystem.update(registry, m_window);
			//now,draw new frame
			m_window.display();



	}
