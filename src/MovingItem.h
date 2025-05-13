//
// Created by patrik on 4/25/25.
//

#ifndef MOVINGITEM_H
#define MOVINGITEM_H

#include <box2d/box2d.h>

#include <SFML/Graphics/Texture.hpp>
#include "SFML/Graphics/Sprite.hpp"

class MovingItem
{
public:
    MovingItem();
    ~MovingItem();

    void Spawn(b2WorldId worldId, b2Vec2 position, float scale);

    void Despawn();

    b2BodyId m_bodyId;
    bool bm_isSpawned;
    sf::Texture m_texture;
    sf::Sprite m_sprite;
};


#endif //MOVINGITEM_H
