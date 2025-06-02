#include "StaticEntity.h"
#include <cassert>
#include <iostream>
#include <SFML/Graphics/ConvexShape.hpp>
#include "../../Constants.h"
using namespace Entity;

StaticEntity::StaticEntity() :
    m_bodyId({}),
    bm_isSpawned(false)
{
};

StaticEntity::StaticEntity(std::string _texturePath, int _textureTopPos, int _textureLeftPos, int _textureWidth,
                           int _textureHeight): texturePath(std::move(_texturePath)),
                                                textureTopPos(_textureTopPos), textureLeftPos(_textureLeftPos),
                                                textureWidth(_textureWidth), textureHeight(_textureHeight),
                                                m_bodyId({}),
                                                bm_isSpawned(false)
{
    m_texture.loadFromFile(texturePath, sf::IntRect(textureLeftPos, textureTopPos, textureWidth, textureHeight));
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

void StaticEntity::setTexture(std::string _texturePath, const int _textureTopPos, const int _textureLeftPos,
                              const int _textureWidth,
                              const int _textureHeight)
{
    texturePath = std::move(_texturePath);
    textureTopPos = _textureTopPos;
    textureLeftPos = _textureLeftPos;
    textureWidth = _textureWidth;
    textureHeight = _textureHeight;

    m_texture.loadFromFile(texturePath, sf::IntRect(textureLeftPos, textureTopPos, textureWidth, textureHeight));
    m_texture.setSmooth(true);
    m_sprite.setTexture(m_texture);
    m_sprite.setScale(.5, .5);
    m_sprite.setOrigin(m_sprite.getLocalBounds().width / 2.f, m_sprite.getLocalBounds().height / 2.f);
}

void StaticEntity::Spawn(b2WorldId worldId, b2Vec2 position, float scale)
{
    assert(false == bm_isSpawned);
    assert(B2_IS_NULL(m_bodyId));

    b2Polygon dynamicBox{b2MakeBox(.1f, .1f)};

    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.density = 1.0f / scale;
    shapeDef.material.friction = 0.2f;
    shapeDef.enableContactEvents = true;
    shapeDef.userData = this;

    //create a dynamic body
    b2BodyDef bodyDef{b2DefaultBodyDef()};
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

void StaticEntity::render(sf::RenderWindow& window)
{
    m_sprite.setTexture(m_texture);
    m_sprite.setPosition(getPosition().x * PPM, getPosition().y * PPM);
    window.draw(m_sprite);
}
