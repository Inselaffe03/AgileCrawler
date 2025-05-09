#include <iostream>
#include <vector>
#include <memory>
#include <cstdlib>
#include "SFML/Window.hpp"
#include <SFML/Graphics.hpp>

int main(int argc, char *argv[]) {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "AgileCrawler", sf::Style::Default, sf::State::Windowed);

    sf::Color color_pink = sf::Color(245, 40, 145, 1);
    sf::Color color_green = sf::Color(100, 250, 50);

    std::vector<std::unique_ptr<sf::Shape>> shapes{};
    sf::CircleShape circleShape(50.f);
    circleShape.setFillColor(color_green);
    circleShape.setPosition(sf::Vector2f(50, 50));

    shapes.emplace_back(std::make_unique<sf::CircleShape>(circleShape));

    // Game Loop
    while(window.isOpen()) {
        // check all the window's events that were triggered since the last iteration of the loop
        while (const std::optional event = window.pollEvent())
        {
            // push space event
            if (event->is<sf::Event::KeyPressed>()) {
                float x = rand() % window.getSize().x;
                float y = rand() % window.getSize().y;
                sf::CircleShape c(50.f);
                c.setFillColor(color_green);
                c.setPosition(sf::Vector2f(x, y));
                shapes.emplace_back(std::make_unique<sf::CircleShape>(c));
            }

            // close event
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        // clear the window
        window.clear(color_pink);
        // draw everything here...

        for (std::unique_ptr<sf::Shape> const &s : shapes) {
            window.draw(*s);
        }

        // end the current frame
        window.display();
    }
    return 0;
}