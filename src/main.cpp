#include <SFML/Graphics.hpp>
#include "game.h"
#include "renderer.h"
#include "move_generator.h"
#include <iostream>

int main() {
    Game game;

    sf::RenderWindow window(sf::VideoMode({800, 800}), "Chess");

    Renderer renderer(game, window);

    while (window.isOpen()) {
        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (event->is<sf::Event::MouseButtonPressed>()) {
                auto mouse = event->getIf<sf::Event::MouseButtonPressed>();
                int file = mouse->position.x / 100;
                int rank = mouse->position.y / 100;
                Square clicked{file, rank};

                game.HandleClick(clicked);
            }
        }

        window.clear(sf::Color(40, 40, 40));
        renderer.Draw();
        window.display();
    }

    return 0;
}