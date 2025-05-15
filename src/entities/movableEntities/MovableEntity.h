//
// Created by Justus on 13.05.2025.
//

#ifndef FH_PROJEKT_MOVABLEENTITY_H
#define FH_PROJEKT_MOVABLEENTITY_H

#include <iostream>
#include <box2d/box2d.h>
#include <SFML/Graphics/Texture.hpp>
#include "SFML/Graphics/Sprite.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include <cassert>

#include "../../Constants.h"


class MovableEntity {
    std::string texturePath;
    int textureTopPos, textureLeftPos, textureWidth, textureHeigth;
    sf::Texture m_texture;
public:
    b2BodyId m_bodyId;
    bool bm_isSpawned;
    sf::Sprite m_sprite;

    MovableEntity(std::string _texturePath, int _textureTopPos, int _textureLeftPos, int _textureWidth,
                  int _textureHeigth);

    ~MovableEntity();

    void Spawn(b2WorldId worldId, b2Vec2 position, float scale);

    void Despawn();

    b2Vec2 getPosition() const;

    b2Vec2 getLinearVelocity() const;

    void setLinearVelocity(b2Vec2 velocity);

    void setLinearVelocity(float x, float y);

    b2Rot getRotation() const;

    void setRotation(b2Rot rotation);

    float getAngularVelocity() const;

    void setAngularVelocity(float a);

    void update();

    void render(sf::RenderWindow &window);

    friend std::ostream &operator<<(std::ostream &os, MovableEntity const &d);
};

#endif //FH_PROJEKT_MOVABLEENTITY_H
