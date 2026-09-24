#include <iostream>
#include <SFML/Graphics.hpp>

int main()
{
    // 1. Create a render window (Width, Height, Window Title)
    // Removed the braces {} inside VideoMode which can cause standard issues in older SFML
    sf::RenderWindow window(sf::VideoMode(800, 600), "SFML Hello World");
    window.setFramerateLimit(60);

    // 2. Create a basic shape to display
    sf::CircleShape shape(100.f);
    shape.setFillColor(sf::Color::Green);
    shape.setPosition(300.f, 200.f);
    const float moveSpeed = 5.0f;

    // 3. Start the main game/application loop
    while (window.isOpen())
    {
        // 4. Process all pending events (SFML 2.x syntax)
        sf::Event event;
        while (window.pollEvent(event))
        {
            // Close the window if the user clicks the 'X' button
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            // Inspect KeyPressed payloads
            if (event.type == sf::Event::KeyPressed)
            {
                // Press Escape to close (SFML 2 uses sf::Keyboard::Escape, not Key::Escape)
                if (event.key.code == sf::Keyboard::Escape) {
                    window.close();
                }

                // Spacebar triggers an instant action (e.g. toggle color)
                if (event.key.code == sf::Keyboard::Space) {
                    shape.setFillColor(shape.getFillColor() == sf::Color::Cyan
                        ? sf::Color::Magenta
                        : sf::Color::Cyan);
                }
            }
        }

        // Real-Time Polling for movement (SFML 2.x syntax)
        sf::Vector2f movement(0.f, 0.f);

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
            movement.y -= moveSpeed;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
            movement.y += moveSpeed;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
            movement.x -= moveSpeed;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            movement.x += moveSpeed;
        }

        shape.move(movement);

        // 5. Render cycle
        window.clear();       // Clear the screen with a black background
        window.draw(shape);   // Draw our shape
        window.display();     // Flip the buffers and display it on screen
    }

    return 0;
}