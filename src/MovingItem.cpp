//
// Created by patrik on 4/25/25.
//

#include <cassert>
#include "MovingItem.h"

MovingItem::MovingItem()
{
    m_bodyId = {};
    bm_isSpawned = false;

    m_texture.loadFromFile("../../assets/moving-items.png", sf::IntRect(32, 32, 100, 100));
    m_texture.setSmooth(true);
    m_sprite.setTexture(m_texture);
    m_sprite.setScale(.5, .5);
    m_sprite.setOrigin(m_sprite.getLocalBounds().width / 2.f, m_sprite.getLocalBounds().height / 2.f);


}

MovingItem::~MovingItem()
{
    if (bm_isSpawned)
    {
        Despawn();
    }
}


void MovingItem::Spawn(b2WorldId worldId, b2Vec2 position, float scale)
{
    assert(bm_isSpawned == false);

    assert(B2_IS_NULL(m_bodyId));

    b2Polygon dynamicBox { b2MakeBox(1.0f, 1.0f) };

    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.density = 1.0f / scale;
    shapeDef.material.friction = 0.2f;

    //create a dynamic body
    b2BodyDef bodyDef = b2DefaultBodyDef();
    bodyDef.type = b2_dynamicBody;
    bodyDef.position = (b2Vec2) { rand() % 640 / 30.0f, rand() % 480 / 30.0f };
    m_bodyId = b2CreateBody(worldId, &bodyDef);
    b2CreatePolygonShape(m_bodyId, &shapeDef, &dynamicBox);

    bm_isSpawned = true;
}


void MovingItem::Despawn()
{
    assert(bm_isSpawned == true);

    b2DestroyBody(m_bodyId);

    bm_isSpawned = false;
}
