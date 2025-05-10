//
// Created by Justus on 10.05.2025.
//

#ifndef FH_PROJEKT_PLAYER_H
#define FH_PROJEKT_PLAYER_H

#include "SFML/Graphics.hpp"

#define PLAYER_SIZE 20


class Player {
    sf::VertexArray triangle;
    sf::Color playerColor {sf::Color::Green};

    sf::Vector2f position;
    sf::Angle rotation;
public:
    Player();
    explicit Player(sf::Vector2f const &startingPosition);
    void move(sf::Vector2f const &movement);
    void rotate(sf::Angle angle);
    sf::Vector2f getPosition() const;
    float getSize() const;

    void render(sf::RenderWindow &window) const;
};


#endif //FH_PROJEKT_PLAYER_H
