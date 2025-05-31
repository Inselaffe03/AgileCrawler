//
// Created by mark- on 30.05.2025.
//

#ifndef PROJECTILE_H
#define PROJECTILE_H

#include "../MovableEntity.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <box2d/box2d.h>

class Projectile : public MovableEntity {
public:
    Projectile(std::string texturePath, int textureTopPos, int textureLeftPos, int textureWidth,
               int textureHeight, float scale, b2Vec2 velocity, float lifetime, int damage);

    void stop();                         // Stoppt das Projektil (setzt Velocity auf 0)
    void setVelocity(const b2Vec2& velocity); // Setzt neue Velocity

    // weitere Methoden ...

private:
    b2Vec2 m_velocity;
    float m_lifetime;
    float m_elapsedTime;
    int m_damage;
};




#endif //PROJECTILE_H