//
// Created by Justus on 10.05.2025.
//

#include "Player.h"
#include <SFML/Graphics.hpp>

Player::Player() {
    // create an array of 3 vertices that define a triangle primitive
    triangle = sf::VertexArray(sf::PrimitiveType::Triangles, 3);

    // define the position of the triangle's points
    triangle[0].position = sf::Vector2f(0, -PLAYER_SIZE);
    triangle[1].position = sf::Vector2f(-PLAYER_SIZE, PLAYER_SIZE);
    triangle[2].position = sf::Vector2f(PLAYER_SIZE, PLAYER_SIZE);

    // define the color of the triangle's points
    triangle[0].color = playerColor;
    triangle[1].color = playerColor;
    triangle[2].color = playerColor;
}

Player::Player(sf::Vector2f const &startingPosition) {
    // create an array of 3 vertices that define a triangle primitive
    triangle = sf::VertexArray(sf::PrimitiveType::Triangles, 3);

    // define the position of the triangle's points
    triangle[0].position = sf::Vector2f(0, -PLAYER_SIZE) + startingPosition;
    triangle[1].position = sf::Vector2f(-PLAYER_SIZE, PLAYER_SIZE) + startingPosition;
    triangle[2].position = sf::Vector2f(PLAYER_SIZE, PLAYER_SIZE) + startingPosition;

    // define the color of the triangle's points
    triangle[0].color = playerColor;
    triangle[1].color = playerColor;
    triangle[2].color = playerColor;
}

void Player::move(sf::Vector2f const &movement) {
    for (int i{0}; i < triangle.getVertexCount(); i++) {
        triangle[i].position += movement;
    }
}

sf::Vector2f Player::getPosition() const {
    return triangle[0].position - sf::Vector2f(0, -4);
}

float Player::getSize() const {
    return PLAYER_SIZE;
}

void Player::render(sf::RenderWindow &window) const {
    window.draw(triangle);
}

