//
// Created by Justus on 10.05.2025.
//

#include "Player.h"
#include <SFML/Graphics.hpp>

Player::Player() :
        triangle(sf::VertexArray(sf::PrimitiveType::Triangles, 3)),
        playerColor(sf::Color::Green),
        position(0, 0) {
    updatePosition();
    updateRotation();
    updateColor();
}

Player::Player(sf::Vector2f const &startingPosition) :
        triangle(sf::VertexArray(sf::PrimitiveType::Triangles, 3)),
        playerColor(sf::Color::Green),
        position(startingPosition) {
    updatePosition();
    updateRotation();
    updateColor();
}

sf::Vector2f Player::getPosition() const {
    return position;
}

void Player::move(sf::Vector2f const &movement) {
    position += movement;
    updatePosition();
}

void Player::setPosition(const sf::Vector2f &_position) {
    position = _position;
    updatePosition();
}

float Player::getSize() const {
    return PLAYER_SIZE;
}

void Player::render(sf::RenderWindow &window) const {
    window.draw(triangle);
}

void Player::updatePosition() {
    // set the triangles vertex position relative to the players position
    triangle[0].position = sf::Vector2f(0, -2 * PLAYER_SIZE) + position;
    triangle[1].position = sf::Vector2f(-PLAYER_SIZE, PLAYER_SIZE) + position;
    triangle[2].position = sf::Vector2f(PLAYER_SIZE, PLAYER_SIZE) + position;
}

void Player::updateRotation() {
    // set the triangles vertex positions relative to the players rotation
    // TODO
}

void Player::updateColor() {
    // define the color of the triangle's points
    triangle[0].color = playerColor;
    triangle[1].color = playerColor;
    triangle[2].color = playerColor;
}

