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
    bodyDef.position = (b2Vec2) {rand() % 640 / 30.0f, rand() % 480 / 30.0f};
    m_bodyId = b2CreateBody(worldId, &bodyDef);
    b2CreatePolygonShape(m_bodyId, &shapeDef, &dynamicBox);

    bm_isSpawned = true;
}

void MovableEntity::Despawn() {

}

void MovableEntity::update() {

}

void MovableEntity::render(sf::RenderWindow &window) const {
    window.draw(m_sprite);
}
