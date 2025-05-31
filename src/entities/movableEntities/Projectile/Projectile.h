//
// Created by Mark Triloff on 30.05.2025.
//

#ifndef PROJECTILE_H
#define PROJECTILE_H

#include "../MovableEntity.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <box2d/box2d.h>
#include <memory>

class Player;

class Projectile : public MovableEntity {
public:
    Projectile(std::string texturePath, int textureTopPos, int textureLeftPos, int textureWidth,
               int textureHeight, float scale, b2Vec2 velocity, float lifetime, int damage);

    void stop(); //Set Velocity to 0
    void setVelocity(const b2Vec2& velocity); //Set Velocity to the given value

    static std::unique_ptr<Projectile>createAndFireFromPlayer(
        b2Vec2 position,
        b2Rot rotation ,
        b2WorldId worldId,
        std::string texturePath,
        int textureWidth,
        int textureHeight,
        float scale
        );

    void update();

private:
    b2Vec2 m_velocity;
    float m_lifetime; // unused, but can be used for future enhancements
    float m_elapsedTime;// unused, but can be used for future enhancements
    int m_damage;
};




#endif //PROJECTILE_H