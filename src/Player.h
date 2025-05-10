//
// Created by Justus on 10.05.2025.
//

#ifndef FH_PROJEKT_PLAYER_H
#define FH_PROJEKT_PLAYER_H

#include "SFML/Graphics.hpp"

#define PLAYER_SIZE 20


class Player {
    sf::VertexArray triangle;
    sf::Color playerColor;

    sf::Vector2f position;
    sf::Angle rotation;

    void updatePosition();
    void updateRotation();
    void updateColor();
public:
    Player();
    explicit Player(sf::Vector2f const &startingPosition);
    sf::Vector2f getPosition() const;
    void move(sf::Vector2f const &movement);
    void setPosition(sf::Vector2f const &position);

    float getRotation() const;
    void rotate(sf::Angle angle);
    void setRotation(sf::Angle const &angle);
    float getSize() const;

    void render(sf::RenderWindow &window) const;
};


#endif //FH_PROJEKT_PLAYER_H
