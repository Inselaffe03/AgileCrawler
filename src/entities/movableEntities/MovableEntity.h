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
public:
    b2BodyId m_bodyId;
    bool bm_isSpawned;
    sf::Texture m_texture;
    sf::Sprite m_sprite;

    MovableEntity();
    ~MovableEntity();

    void Spawn(b2WorldId worldId, b2Vec2 position, float scale);
    void Despawn();

    void getPosition();
    void setPosition();
    void movePosition();

    void getRotation();
    void setRotation();
    void moveRotation();

    void update();
    void render(sf::RenderWindow &window);

};

#endif //FH_PROJEKT_MOVABLEENTITY_H
