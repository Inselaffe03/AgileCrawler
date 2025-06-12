#include "StaticEntity.h"

using namespace Entity;

StaticEntity::StaticEntity() :
        m_bodyId({}),
        bm_isSpawned(false)
{
};

StaticEntity::StaticEntity(std::string _texturePath, int _textureTopPos, int _textureLeftPos, int _textureWidth,
                           int _textureHeight) :
        m_bodyId({}), bm_isSpawned(false)
{
    addTexture(_texturePath, _textureTopPos, _textureLeftPos, _textureWidth, _textureHeight);
    m_currentTextureIndex = 0;
}

StaticEntity::~StaticEntity()
{
    if (bm_isSpawned)
    {
        Despawn();
    }
}

void StaticEntity::addTexture(std::string _texturePath, const int _textureTopPos, const int _textureLeftPos,
                              const int _textureWidth,
                              const int _textureHeight)
{
    sf::Texture texture;
    texture.loadFromFile(_texturePath, sf::IntRect(_textureLeftPos, _textureTopPos, _textureWidth, _textureHeight));
    texture.setSmooth(true);
    m_textures.emplace_back(texture);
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
    m_sprite.setTexture(m_textures[m_currentTextureIndex]);
    m_sprite.setScale(0.75, .75); // TODO scale as parameter?
    m_sprite.setPosition(getPosition().x * PPM, getPosition().y * PPM);
    window.draw(m_sprite);
}

void StaticEntity::setCurrentTextureIndex(int newTextureIndex)
{
    m_currentTextureIndex = newTextureIndex;
}
