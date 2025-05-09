#include <iostream>
#include <vector>
#include <memory>
#include <cstdlib>
#include "SFML/Window.hpp"
#include <SFML/Graphics.hpp>

#define PLAYER_SPEED 5

int main(int argc, char *argv[]) {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "AgileCrawler", sf::Style::Default, sf::State::Windowed);

    sf::Color color_pink = sf::Color(245, 40, 145);
    sf::Color color_green = sf::Color(100, 250, 50);
    sf::Color color_red = sf::Color(250, 30, 50);

    std::vector<std::unique_ptr<sf::Shape>> shapes{};
    sf::CircleShape player(25.f);
    player.setFillColor(color_green);
    player.setPosition(sf::Vector2f(50, 50));
    sf::Vector2f player_velocity {0, 0};

    // Game Loop
    while (window.isOpen()) {
        // check all the window's events that were triggered since the last iteration of the loop
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::KeyPressed>()) {
                if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::W) {
                    player_velocity.y -= PLAYER_SPEED;
                }
                if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::A) {
                    player_velocity.x -= PLAYER_SPEED;
                }
                if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::S) {
                    player_velocity.y += PLAYER_SPEED;
                }
                if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::D) {
                    player_velocity.x += PLAYER_SPEED;
                }
                if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::Space) {
                    // Spawn a random positioned Circle
                    float x = rand() % window.getSize().x;
                    float y = rand() % window.getSize().y;
                    sf::CircleShape c(50.f);
                    c.setFillColor(color_red);
                    c.setPosition(sf::Vector2f(x, y));
                    shapes.emplace_back(std::make_unique<sf::CircleShape>(c));
                }
            }
            // close event
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        // update
        player.setPosition(player.getPosition() + player_velocity);
        player_velocity.x = 0;
        player_velocity.y = 0;


        // draw
        // clear the window
        window.clear(color_pink);
        // draw everything here...

        for (std::unique_ptr<sf::Shape> const &s: shapes) {
            window.draw(*s);
        }
        window.draw(player);

        // end the current frame
        window.display();
    }
    return 0;
}