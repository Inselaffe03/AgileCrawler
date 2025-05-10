//
// Created by Justus on 10.05.2025.
//

#ifndef FH_PROJEKT_PLAYER_H
#define FH_PROJEKT_PLAYER_H

#include "SFML/Graphics.hpp"

#define PLAYER_SIZE 20


class Player {
    sf::Vector2f const relative_vertex_0 {0,  -2 * PLAYER_SIZE};
    sf::Vector2f const relative_vertex_1 {-PLAYER_SIZE, PLAYER_SIZE};
    sf::Vector2f const relative_vertex_2 {PLAYER_SIZE, PLAYER_SIZE};
    sf::VertexArray triangle;
    sf::Color playerColor;

    sf::Vector2f position;
    sf::Angle rotation;

    void updatePosition();
    void updateRotation();
    void updateColor();
public:
    Player();
    explicit Player(sf::Vector2f const &startingPosition, sf::Angle const &_angle);
    sf::Vector2f getPosition() const;
    void move(sf::Vector2f const &movement);
    void setPosition(sf::Vector2f const &position);

    sf::Angle getRotation() const;
    void rotate(sf::Angle const angle);
    void setRotation(sf::Angle const &angle);

    float getSize() const;

    void render(sf::RenderWindow &window) const;
};


#endif //FH_PROJEKT_PLAYER_H
