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
    Projectile(std::string texturePath, int textureTopPos, int textureLeftPos, int textureWidth, int textureHeight,
               float scale, b2Vec2 velocity, float lifetime, int damage);

    void update(float deltaTime);
    void render(sf::RenderWindow& window);
    void onCollision();

    int getDamage() const;

private:
    b2Vec2 m_velocity;   // Geschwindigkeit und Richtung
    float m_lifetime;    // Lebensdauer des Projektils
    float m_elapsedTime; // Verstrichene Zeit
    int m_damage;        // Schaden des Projektils

};

#endif //PROJECTILE_H