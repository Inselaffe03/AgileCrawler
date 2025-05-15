//
// Created by Justus on 13.05.2025.
//

#ifndef FH_PROJEKT_MOVABLEENTITY_H
#define FH_PROJEKT_MOVABLEENTITY_H

#include <box2d/box2d.h>
#include <SFML/Graphics/Texture.hpp>
#include "SFML/Graphics/Sprite.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include <cassert>


class MovableEntity {
    std::string texturePath;
    int textureTopPos, textureLeftPos, textureWidth, textureHeigth;
    sf::Texture m_texture;
    sf::Vector2<float> velocity;
public:
    b2BodyId m_bodyId;
    bool bm_isSpawned;
    sf::Sprite m_sprite;

    MovableEntity(std::string _texturePath, int _textureTopPos, int _textureLeftPos, int _textureWidth,
                  int _textureHeigth);

    ~MovableEntity();

    void Spawn(b2WorldId worldId, sf::Vector2<float> position, float scale);

    void Despawn();

    sf::Vector2<float> getPosition() const;

    void setPosition(sf::Vector2<float> absolutePosition);

    void setPosition(float x, float y);

    void movePosition(sf::Vector2<float> relativeMovement);

    sf::Vector2<float> getVelocity();

    void setVelocity(sf::Vector2<float> _velocity);

    void setVelocity(float x, float y);

    void setVelocity_x(float x);

    void setVelocity_y(float y);

    void getRotation();

    void setRotation();

    void moveRotation();

    void update();

    void render(sf::RenderWindow &window) const;

};

#endif //FH_PROJEKT_MOVABLEENTITY_H
