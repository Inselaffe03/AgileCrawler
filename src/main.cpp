#include <iostream>
#include <vector>
#include <memory>
#include <cstdlib>
#include <cmath>
#include "SFML/Window.hpp"
#include "SFML/Graphics.hpp"
#include "Player.h"

#define PLAYER_SPEED 5
#define FPS 60

int main(int argc, char *argv[]) {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "AgileCrawler", sf::Style::Default, sf::State::Windowed);
    window.setKeyRepeatEnabled(false); // Eine Taste halten führt nicht mehr zu mehreren KeyPressed Events
    window.setFramerateLimit(FPS);

    sf::Color color_pink = sf::Color(245, 40, 145);
    sf::Color color_green = sf::Color(100, 250, 50);
    sf::Color color_red = sf::Color(250, 30, 50);

    sf::Vector2i mousePosition;
    sf::Vector2i relativeMousePosition;

    std::vector<std::unique_ptr<sf::Shape>> shapes{};

    Player player(sf::Vector2f(50.f, 50.f), sf::Angle(sf::radians(0)));
    sf::Vector2f player_velocity(0, 0);

    // Game Loop
    while (window.isOpen()) {
        // check all the window's events that were triggered since the last iteration of the loop
        while (const std::optional event = window.pollEvent()) {
            if (auto const *keyPressed{event->getIf<sf::Event::KeyPressed>()}) {
                if (keyPressed->scancode == sf::Keyboard::Scancode::W) {
                    player_velocity.y = -PLAYER_SPEED;
                }
                if (keyPressed->scancode == sf::Keyboard::Scancode::A) {
                    player_velocity.x = -PLAYER_SPEED;
                }
                if (keyPressed->scancode == sf::Keyboard::Scancode::S) {
                    player_velocity.y = PLAYER_SPEED;
                }
                if (keyPressed->scancode == sf::Keyboard::Scancode::D) {
                    player_velocity.x = PLAYER_SPEED;
                }
                if (keyPressed->scancode == sf::Keyboard::Scancode::Space) {
                    // Spawn a random positioned Circle
                    float x = rand() % window.getSize().x;
                    float y = rand() % window.getSize().y;
                    sf::CircleShape c(50.f);
                    c.setFillColor(color_red);
                    c.setPosition(sf::Vector2f(x, y));
                    shapes.emplace_back(std::make_unique<sf::CircleShape>(c));
                }
            }
            if (auto const *keyReleased = event->getIf<sf::Event::KeyReleased>()) {
                if (keyReleased->scancode == sf::Keyboard::Scancode::W) {
                    player_velocity.y = 0;
                }
                if (keyReleased->scancode == sf::Keyboard::Scancode::A) {
                    player_velocity.x = 0;
                }
                if (keyReleased->scancode == sf::Keyboard::Scancode::S) {
                    player_velocity.y = 0;
                }
                if (keyReleased->scancode == sf::Keyboard::Scancode::D) {
                    player_velocity.x = 0;
                }
            }
            if (auto const *mouseMoved = event->getIf<sf::Event::MouseMoved>()) {
                mousePosition = mouseMoved->position;
            }
            // close event
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        // update loop
        if (player.getPosition().x < (player.getSize() / 2) && player_velocity.x < 0) {
            player_velocity.x = 0;
        }
        if (player.getPosition().x > (window.getSize().x - player.getSize() / 2) && player_velocity.x > 0) {
            player_velocity.x = 0;
        }
        if (player.getPosition().y < (player.getSize() / 2) && player_velocity.y < 0) {
            player_velocity.y = 0;
        }
        if (player.getPosition().y > (window.getSize().y - player.getSize() / 2) && player_velocity.y > 0) {
            player_velocity.y = 0;
        }
        // change player position
        relativeMousePosition = sf::Vector2i(
                mousePosition.x - player.getPosition().x,
                mousePosition.y - player.getPosition().y
        );
        player.setRotation(sf::radians(std::atan2(relativeMousePosition.y, relativeMousePosition.x)));
        player.movePosition(player_velocity);
        player.updatePosition();

        // draw
        // clear the window
        window.clear(color_pink);
        // draw everything here...

        for (std::unique_ptr<sf::Shape> const &s: shapes) {
            window.draw(*s);
        }
        player.render(window);

        // end the current frame
        window.display();
    }
    return 0;
}