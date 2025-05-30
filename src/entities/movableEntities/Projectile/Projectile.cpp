//
// Created by mark- on 30.05.2025.
//

#include "Projectile.h"

Projectile::Projectile(std::string texturePath, int textureTopPos, int textureLeftPos, int textureWidth, int textureHeight,
                       float scale, b2Vec2 velocity, float lifetime, int damage)
    : MovableEntity(texturePath, textureTopPos, textureLeftPos, textureWidth, textureHeight, scale),
      m_velocity(velocity), m_lifetime(lifetime), m_damage(damage), m_elapsedTime(0.0f) {}

void Projectile::update(float deltaTime) {
    // Lebensdauer aktualisieren
    m_elapsedTime += deltaTime;
    if (m_elapsedTime >= m_lifetime) {
        Despawn();
        return;
    }


}

void Projectile::render(sf::RenderWindow& window) {
    m_sprite.setPosition(getPosition().x * PPM, getPosition().y * PPM);
    m_sprite.setRotation(b2Rot_GetAngle(getRotation()) * 180.0f / M_PI); // Grad statt Radianten
    window.draw(m_sprite);
}

void Projectile::onCollision() {
    // Verhalten bei Kollision (z. B. Zerstören)
    Despawn();
}

int Projectile::getDamage() const {
    return m_damage;
}