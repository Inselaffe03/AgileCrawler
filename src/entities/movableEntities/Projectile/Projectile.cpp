//
// Created by Mark Triloff on 30.05.2025.
//

#include "Projectile.h"
#include "../Player/Player.h"
#include <cmath>
#include <memory>
#include "../../../Settings/AudioManager.h"

Projectile::Projectile(std::string texturePath, int textureTopPos, int textureLeftPos, int textureWidth,
                       int textureHeight,
                       float scale, b2Vec2 velocity, float lifetime, int damage, ProjectileType type, bool deleteOnCollision)
    : MovableEntity(texturePath, textureTopPos, textureLeftPos, textureWidth, textureHeight, scale),
      m_velocity(velocity), m_lifetime(lifetime), m_damage(damage), m_elapsedTime(0.0f), m_type(type), m_deleteOnCollision(deleteOnCollision)
{

}

void Projectile::stop() {
    m_velocity = b2Vec2{0.0f, 0.0f};
}


void Projectile::update(float deltaTime)
{
    constexpr float ROTATION_THRESHOLD = 0.1f;
    // Prüfe, ob sich die Ausrichtung stark verändert hat
    if (prefRotation.size() > 10) {
        float angleA = std::atan2(prefRotation[10].s, prefRotation[10].c);
        float angleB = std::atan2(prefRotation.back().s, prefRotation.back().c);
        float angleDiff = std::fabs(angleA - angleB);

        // Winkeldifferenz auf [0, PI] normalisieren
        if (angleDiff > PI) {
            angleDiff = 2 * PI - angleDiff;
        }

        // Wenn Drehung zu stark abweicht → Bewegung stoppen
        if (angleDiff > ROTATION_THRESHOLD) {
            setLinearVelocity(b2Vec2{0.0f, 0.0f});
            setAngularVelocity(0.0f);
            if (m_elapsedTime < m_lifetime*11/12){
                m_elapsedTime = m_lifetime*11/12;
            }
        }
    }
    // Zeitbasis: 1 Frame = 1/60 Sekunden
    // Verstrichene Zeit erhöhen
    m_elapsedTime += deltaTime;

    if (m_elapsedTime >= m_lifetime) {
        // Geschwindigkeit auf 0 setzen
        setLinearVelocity(b2Vec2{0.0f, 0.0f});
        setRotation(b2MakeRot(0.0f));  // Rotation auf 0 setzen
        m_timeExceeded = true;
    } else {
        // Normale Kraft anwenden
        b2Body_ApplyForceToCenter(m_bodyId, getLinearVelocity(), false);
    }
    prefRotation.push_back(getRotation());
}


std::unique_ptr<Projectile> Projectile::createAndFireFromPlayer(b2Vec2 position, b2Rot rotation, b2WorldId worldId,
                                                                std::string texturePath, int textureWidth,
                                                                int textureHeight, float scale, b2Vec2 velocity, ProjectileType type, int damage)
{

    float rotationRad = std::atan2(rotation.s, rotation.c);

    // 90 Grad hinzufügen
    float adjustedRotationRad = rotationRad + (3.14159265f / 2.0f);

    float speed = 30.0f;
    b2Vec2 direction = { std::cos(adjustedRotationRad), std::sin(adjustedRotationRad) };
    if (velocity == b2Vec2_zero)
        velocity = speed * direction;

    auto projectile = std::make_unique<Projectile>(
        texturePath, 0, 0, textureWidth, textureHeight, scale,
        b2Vec2{0.0f, 0.0f}, 2.5f, damage, type, type == MAGIC
    );

    float offsetDistance = 2.0f;
    b2Vec2 spawnPosition = position + direction * offsetDistance;

    projectile->Spawn(worldId, spawnPosition);
    projectile->setLinearVelocity(velocity);
    projectile->setRotation(b2MakeRot(adjustedRotationRad));

    AudioManager::getInstance().playSound("projectile_fire");

    return projectile;
}

void Projectile::setVelocity(b2Vec2& velocity) {
    m_velocity = velocity;
}

b2Vec2 Projectile::getVelocity() {
    return m_velocity;
}

void Projectile::setDamage(int damage) {
    m_damage = damage;
}

int Projectile::getDamage() {
    return m_damage;
}



