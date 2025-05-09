#include <iostream>
#include <vector>
#include <memory>
#include <cstdlib>
#include "SFML/Window.hpp"
#include <SFML/Graphics.hpp>

#define PLAYER_SPEED 2
#define FPS 60

int main(int argc, char *argv[]) {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "AgileCrawler", sf::Style::Default, sf::State::Windowed);
    window.setKeyRepeatEnabled(false); // Eine Taste halten führt nicht mehr zu mehreren KeyPressed Events
    window.setFramerateLimit(FPS);

    sf::Color color_pink = sf::Color(245, 40, 145);
    sf::Color color_green = sf::Color(100, 250, 50);
    sf::Color color_red = sf::Color(250, 30, 50);

    std::vector<std::unique_ptr<sf::Shape>> shapes{};
    sf::CircleShape player(25.f);
    player.setFillColor(color_green);
    player.setPosition(sf::Vector2f(50, 50)); // Player position ist relativ zur oberen linken Ecke der Shape
    sf::Vector2f player_velocity{0, 0};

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
            // close event
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        // update loop
        std::cout << "pos: " << player.getPosition().x << " " << player.getPosition().x << std::endl;
        std::cout << "vel: " << player_velocity.x << " " << player_velocity.y << std::endl;
        if (player.getPosition().x < 0 && player_velocity.x < 0) {
            player_velocity.x = 0;
        }
        if (player.getPosition().x > (window.getSize().x - 2 * player.getRadius()) && player_velocity.x > 0) {
            player_velocity.x = 0;
        }
        if (player.getPosition().y < 0 && player_velocity.y < 0) {
            player_velocity.y = 0;
        }
        if (player.getPosition().y > (window.getSize().y - 2 * player.getRadius()) && player_velocity.y > 0) {
            player_velocity.y = 0;
        }
        // change player position
        player.setPosition(player.getPosition() + player_velocity);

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