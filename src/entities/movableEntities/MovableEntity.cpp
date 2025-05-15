//
// Created by Justus on 13.05.2025.
//

#include "MovableEntity.h"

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

void MovableEntity::Spawn(b2WorldId worldId, sf::Vector2<float> position, float scale) {
    assert(bm_isSpawned == false);
    assert(B2_IS_NULL(m_bodyId));

    b2Polygon dynamicBox{b2MakeBox(1.0f, 1.0f)};

    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.density = 1.0f / scale;
    shapeDef.material.friction = 0.2f;

    //create a dynamic body
    b2BodyDef bodyDef = b2DefaultBodyDef();
    bodyDef.type = b2_dynamicBody;
    bodyDef.position = (b2Vec2) {rand() % 640 / 30.0f, rand() % 480 / 30.0f};
    m_bodyId = b2CreateBody(worldId, &bodyDef);
    b2CreatePolygonShape(m_bodyId, &shapeDef, &dynamicBox);

    bm_isSpawned = true;

    setPosition(position);
}

void MovableEntity::Despawn() {

}

sf::Vector2<float> MovableEntity::getPosition() const {
    b2Vec2 pos = b2Body_GetPosition(m_bodyId);
    return {pos.x, pos.y};
}

void MovableEntity::setPosition(sf::Vector2<float> absolutePosition) {
    m_sprite.setPosition(absolutePosition);
}

void MovableEntity::setPosition(float x, float y) {
    setPosition(sf::Vector2<float>(x, y));
}

void MovableEntity::movePosition(sf::Vector2<float> relativeMovement) {
    setPosition(getPosition() + relativeMovement);
}

sf::Vector2<float> MovableEntity::getVelocity() {
    return velocity;
}

void MovableEntity::setVelocity(sf::Vector2<float> _velocity) {
    velocity = _velocity;
}

void MovableEntity::setVelocity(float x, float y) {
    velocity.x = x;
    velocity.y = y;
}

void MovableEntity::setVelocity_x(float x) {
    velocity.x = x;
}

void MovableEntity::setVelocity_y(float y) {
    velocity.y = y;
}

void MovableEntity::update() {
    movePosition(velocity);
}

void MovableEntity::render(sf::RenderWindow &window) const {
    window.draw(m_sprite);
}
