//
// Created by Justus on 13.05.2025.
//

#include "MovableEntity.h"
#include "../../entityHandler.h"
#include <utility>

using namespace Entity;

MovableEntity::MovableEntity(
    std::string _texturePath,
    int const _textureTopPos, int const _textureLeftPos,
    int _textureWidth, int _textureHeigth,
    float _scale
) : texturePath(std::move(_texturePath)),
    textureTopPos(_textureTopPos), textureLeftPos(_textureLeftPos),
    textureWidth(_textureWidth), textureHeigth(_textureHeigth),
    scale(_scale),
    m_bodyId({}),
    bm_isSpawned(false)
{
    m_texture.loadFromFile(texturePath, sf::IntRect(textureLeftPos, textureTopPos, textureWidth, textureHeigth));
    m_texture.setSmooth(true);
    m_sprite.setTexture(m_texture);
    float maxWidth = textureWidth > textureHeigth ? textureWidth : textureHeigth;
    m_sprite.setScale(scale * (60 / maxWidth), scale * (60 / maxWidth));
    m_sprite.setOrigin(m_sprite.getLocalBounds().width / 2.f, m_sprite.getLocalBounds().height / 2.f);
}

MovableEntity::~MovableEntity()
{
    if (bm_isSpawned)
    {
        Despawn();
    }
}

void MovableEntity::Spawn(b2WorldId worldId, b2Vec2 position, b2BodyType type)
{
    assert(false == bm_isSpawned);
    assert(B2_IS_NULL(m_bodyId));

    b2Polygon dynamicBox { b2MakeBox(scale, scale / 2) };

    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.density = 1.0f * scale;
    shapeDef.material.friction = 0.2f;
    shapeDef.enableContactEvents = true;
    shapeDef.userData = this;

    //create a dynamic body
    b2BodyDef bodyDef { b2DefaultBodyDef() };
    bodyDef.type = type;
    bodyDef.position = position;
    m_bodyId = b2CreateBody(worldId, &bodyDef);
     b2CreatePolygonShape(m_bodyId, &shapeDef, &dynamicBox);

    bm_isSpawned = true;
}

void MovableEntity::Despawn()
{
    assert(bm_isSpawned == true);

    b2DestroyBody(m_bodyId);

    bm_isSpawned = false;
}

b2Vec2 MovableEntity::getPosition() const
{
    return b2Body_GetPosition(m_bodyId);
}

b2Vec2 MovableEntity::getLinearVelocity() const
{
    return b2Body_GetLinearVelocity(m_bodyId);
}

void MovableEntity::setLinearVelocity(b2Vec2 velocity) const
{
    b2Body_SetLinearVelocity(m_bodyId, velocity);
}

void MovableEntity::setLinearVelocity(float x, float y) const
{
    setLinearVelocity((b2Vec2) { x, y });
}

b2Rot MovableEntity::getRotation() const
{
    return b2Body_GetRotation(m_bodyId);
}

void MovableEntity::setRotation(b2Rot rotation) const
{
    b2Body_SetTransform(m_bodyId, getPosition(), rotation);
}

float MovableEntity::getAngularVelocity() const
{
    return b2Body_GetAngularVelocity(m_bodyId);
}

void MovableEntity::setAngularVelocity(float a) const
{
    b2Body_SetAngularVelocity(m_bodyId, a);
}

void MovableEntity::update(float deltaTime)
{
    b2Body_ApplyForceToCenter(m_bodyId, getLinearVelocity(), false);
    //b2Body_ApplyAngularImpulse(m_bodyId, getRotation(), false);
}

void MovableEntity::render(sf::RenderWindow& window)
{
    // Render the sprite
    m_sprite.setPosition(getPosition().x * PPM, getPosition().y * PPM);
    m_sprite.setRotation(b2Rot_GetAngle(getRotation()) * DEG_PER_RAD);
    window.draw(m_sprite);
}

void MovableEntity::updateEffects()
{

}

bool MovableEntity::hasEffect(const effectType effectType) const
{
    return std::any_of(
        m_currentEffects.begin(),
        m_currentEffects.end(),
        [&](const Effects& e)
        {
            return e.m_effectType == effectType;
        }
    );
}

void MovableEntity::onHit(int damage) const
{
    sf::Vector2f position { this->getPosition().x * PPM, this->getPosition().y * PPM };
    entityHandler::getInstance().createFadingText("- " + std::to_string(damage), position, sf::Color::Red);
}

std::ostream& operator<<(std::ostream& os, const MovableEntity& d)
{
    os << "MovableEntity{ pos_x: " << d.getPosition().x << " pos_y: " << d.getPosition().y << " vel_x: " << d.
            getLinearVelocity().x << " vel_y: " << d.getLinearVelocity().y << " rotation: " << d.getRotation().c <<
            " }";
    return os;
}

void MovableEntity::setPosition(b2Vec2 _position) {
    b2Body_SetTransform(m_bodyId, _position, getRotation());
}

void MovableEntity::setPosition(float x, float y) {
    b2Body_SetTransform(m_bodyId, {x, y}, getRotation());
}
