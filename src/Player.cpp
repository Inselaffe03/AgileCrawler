//
// Created by Justus on 10.05.2025.
//

#include "Player.h"
#include <SFML/Graphics.hpp>
#include <cmath>

Player::Player() :
        triangle(sf::VertexArray(sf::PrimitiveType::Triangles, 3)),
        playerColor(sf::Color::Green),
        position(0, 0),
        rotation(sf::radians(0)) {
    updatePosition();
    updateRotation();
    updateColor();
}

Player::Player(sf::Vector2f const &startingPosition, sf::Angle const &_angle) :
        triangle(sf::VertexArray(sf::PrimitiveType::Triangles, 3)),
        playerColor(sf::Color::Green),
        position(startingPosition),
        rotation(_angle) {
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

sf::Angle Player::getRotation() const {
    return rotation;
}

void Player::rotate(sf::Angle angle) {
}

void Player::setRotation(const sf::Angle &angle) {
    rotation = angle;
}

float Player::getSize() const {
    return PLAYER_SIZE;
}

void Player::render(sf::RenderWindow &window) const {
    window.draw(triangle);
}

void Player::updatePosition() {
    // set the triangles vertex position relative to the players position
    // resets the rotation of the player
    sf::Vector2f pos_0 = relative_vertex_0.rotatedBy(sf::Angle(rotation)) + position;
    triangle[0].position.x = pos_0.x;
    triangle[0].position.y = pos_0.y;
    sf::Vector2f pos_1 = relative_vertex_1.rotatedBy(sf::Angle(rotation)) + position;
    triangle[1].position.x = pos_1.x;
    triangle[1].position.y = pos_1.y;
    sf::Vector2f pos_2 = relative_vertex_2.rotatedBy(sf::Angle(rotation)) + position;
    triangle[2].position.x = pos_2.x;
    triangle[2].position.y = pos_2.y;
}

void Player::updateRotation() {
}

void Player::updateColor() {
    // define the color of the triangle's points
    triangle[0].color = playerColor;
    triangle[1].color = playerColor;
    triangle[2].color = playerColor;
}

