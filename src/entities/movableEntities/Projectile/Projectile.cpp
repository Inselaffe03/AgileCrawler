//
// Created by mark- on 30.05.2025.
//

#include "Projectile.h"

Projectile::Projectile(std::string texturePath, int textureTopPos, int textureLeftPos, int textureWidth,
                       int textureHeight,
                       float scale, b2Vec2 velocity, float lifetime, int damage)
    : MovableEntity(texturePath, textureTopPos, textureLeftPos, textureWidth, textureHeight, scale),
      m_velocity(velocity), m_lifetime(lifetime), m_damage(damage), m_elapsedTime(0.0f)
{

}

void Projectile::stop() {
    m_velocity = b2Vec2{0.0f, 0.0f};
}

void Projectile::setVelocity(const b2Vec2& velocity) {
    m_velocity = velocity;
}


