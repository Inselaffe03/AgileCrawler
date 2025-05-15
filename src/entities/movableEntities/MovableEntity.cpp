//
// Created by Justus on 13.05.2025.
//

#include "MovableEntity.h"
#include "SFML/System/Vector2.hpp"
#include "SFML/Graphics/RenderWindow.hpp"

MovableEntity::MovableEntity(
        std::string const _texturePath,
        int const _textureTopPos, int const _textureLeftPos,
        int _textureWidth, int _textureHeigth
) :
        texturePath(_texturePath),
        textureTopPos(_textureTopPos), textureLeftPos(_textureLeftPos),
        textureWidth(_textureWidth), textureHeigth(_textureHeigth) {
    m_bodyId = {};
    bm_isSpawned = false;

    m_texture.loadFromFile(texturePath, sf::IntRect(textureTopPos, textureLeftPos, textureWidth, textureHeigth));
    m_texture.setSmooth(true);
    m_sprite.setTexture(m_texture);
    m_sprite.setScale(.5, .5);
    m_sprite.setOrigin(m_sprite.getLocalBounds().width / 2.f, m_sprite.getLocalBounds().height / 2.f);
}

MovableEntity::~MovableEntity() {
    if (bm_isSpawned) {
        Despawn();
    }
}

void MovableEntity::Spawn(b2WorldId worldId, b2Vec2 position, float scale) {
    assert(bm_isSpawned == false);
    assert(B2_IS_NULL(m_bodyId));

    b2Polygon dynamicBox{b2MakeBox(1.0f, 1.0f)};

    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.density = 1.0f / scale;
    shapeDef.material.friction = 0.2f;

    //create a dynamic body
    b2BodyDef bodyDef = b2DefaultBodyDef();
    bodyDef.type = b2_dynamicBody;
    bodyDef.position = position;
    m_bodyId = b2CreateBody(worldId, &bodyDef);
    b2CreatePolygonShape(m_bodyId, &shapeDef, &dynamicBox);

    bm_isSpawned = true;
}

void MovableEntity::Despawn() {

}

b2Vec2 MovableEntity::getPosition() const {
    return b2Body_GetPosition(m_bodyId);
}

b2Vec2 MovableEntity::getLinearVelocity() const {
    return b2Body_GetLinearVelocity(m_bodyId);
}

void MovableEntity::setLinearVelocity(b2Vec2 velocity) {
    b2Body_SetLinearVelocity(m_bodyId, velocity);
}

void MovableEntity::setLinearVelocity(float x, float y) {
    setLinearVelocity((b2Vec2) {x, y});
}

b2Rot MovableEntity::getRotation() const {
    return b2Body_GetRotation(m_bodyId);
}

void MovableEntity::setRotation(b2Rot rotation) {
    b2Body_SetTransform(m_bodyId, getPosition(), rotation);
}

float MovableEntity::getAngularVelocity() const {
    return b2Body_GetAngularVelocity(m_bodyId);
}

void MovableEntity::setAngularVelocity(float a) {
    b2Body_SetAngularVelocity(m_bodyId, a);
}

void MovableEntity::update() {
    b2Body_ApplyForceToCenter(m_bodyId, getLinearVelocity(), false);
    //b2Body_ApplyAngularImpulse(m_bodyId, getRotation(), false);
}

void MovableEntity::render(sf::RenderWindow &window) {
    m_sprite.setPosition(getPosition().x * PPM, getPosition().y * PPM);
    m_sprite.setRotation(b2Rot_GetAngle(getRotation()) * DEG_PER_RAD);
    window.draw(m_sprite);
}

std::ostream &operator<<(std::ostream &os, const MovableEntity &d) {
    b2Vec2 pos = d.getPosition();
    b2Vec2 vel = d.getLinearVelocity();
    os << "MovableEntity{ pos_x: " << pos.x << " pos_y: " << pos.y << " vel_x: " << vel.x << " vel_y: " << vel.y << " rotation: " << d.getRotation().c << " }";
    return os;
}
