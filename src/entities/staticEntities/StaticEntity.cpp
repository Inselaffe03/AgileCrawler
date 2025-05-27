//
// Created by pat on 5/20/25.
//

#include "StaticEntity.h"
#include <cassert>
#include <iostream>
#include <SFML/Graphics/ConvexShape.hpp>
#include "../../Constants.h"
using namespace Entity;
StaticEntity::StaticEntity(std::string _texturePath, int _textureTopPos, int _textureLeftPos, int _textureWidth,
                           int _textureHeigth): texturePath(std::move(_texturePath)),
                                                textureTopPos(_textureTopPos), textureLeftPos(_textureLeftPos),
                                                textureWidth(_textureWidth), textureHeigth(_textureHeigth),
                                                m_bodyId({}),
                                                bm_isSpawned(false)
{
    m_texture.loadFromFile(texturePath, sf::IntRect(textureTopPos, textureLeftPos, textureWidth, textureHeigth));
    m_texture.setSmooth(true);
    m_sprite.setTexture(m_texture);
    m_sprite.setScale(.5, .5);
    m_sprite.setOrigin(m_sprite.getLocalBounds().width / 2.f, m_sprite.getLocalBounds().height / 2.f);
}

StaticEntity::~StaticEntity()
{
    if (bm_isSpawned)
    {
        Despawn();
    }
}

void StaticEntity::Spawn(b2WorldId worldId, b2Vec2 position, float scale)
{
    assert(false == bm_isSpawned);
    assert(B2_IS_NULL(m_bodyId));

    b2Polygon dynamicBox { b2MakeBox(.1f, .1f) };

    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.density = 1.0f / scale;
    shapeDef.material.friction = 0.2f;
    shapeDef.enableContactEvents = true;
    shapeDef.userData = this;

    //create a dynamic body
    b2BodyDef bodyDef { b2DefaultBodyDef() };
    bodyDef.type = b2_staticBody;
    bodyDef.position = position;
    m_bodyId = b2CreateBody(worldId, &bodyDef);
    b2CreatePolygonShape(m_bodyId, &shapeDef, &dynamicBox);

    bm_isSpawned = true;
}

void StaticEntity::Despawn()
{
    assert(bm_isSpawned == true);

    b2DestroyBody(m_bodyId);


    bm_isSpawned = false;
}

b2Vec2 StaticEntity::getPosition() const
{
    return b2Body_GetPosition(m_bodyId);
}
void StaticEntity::setPositionStart(b2Vec2 position)
{
    m_startPos = position;
}

b2Vec2 StaticEntity::getPositionStart() const
{
    return m_startPos;
}

void StaticEntity::render(sf::RenderWindow& window)
{

    m_sprite.setTexture(m_texture);
    m_sprite.setPosition(getPosition().x * PPM, getPosition().y * PPM);
    window.draw(m_sprite);

}
