//
// Created by pat on 5/15/25.
//

#include "rangedEnemy.h"

#include <optional>

#include "rayCasting.h"
#include "../../../entityHandler.h"
using namespace Entity;

void rangedEnemy::move(const b2Vec2& target, Room& room)
{
    if (inReach(target))
    {
        setLinearVelocity(0.0f, 0.0f);
        return;
    }

    //b2Vec2 direction { getPosition().x - target.x, getPosition().y - target.y };
    b2Vec2 direction { target.x - getPosition().x, target.y - getPosition().y };
    float length = sqrt(direction.x * direction.x + direction.y * direction.y);

    if (length > 0)
    {
        direction.x /= length;
        direction.y /= length;
    }

    setLinearVelocity(direction.x * m_movementSpeed, direction.y * m_movementSpeed);
}

void rangedEnemy::doAttack(Player *player, const b2WorldId& worldId, Room& room)
{
    ++m_frameCounter;
    //auto target { findPlayerPos( /*EINE INSTANZ vom player*/) };
    //moving towards the player
    //if inReach(target) swing sword
    if (!m_weapon && inReach(player->getPosition()))
    {
        equipWeapon(worldId);
    }

    auto rayStart = this->getPosition(); // Enemy's current position
    auto s = b2Vec2 { -getRotation().s, getRotation().c }; // FOV direction
    auto rayEnd = rayStart + s * m_attackRange * 5;// FOV-Richtung

    // Perform the raycast
    bool seePlayer {performRaycastAndCheckHit(rayStart, rayEnd, player->m_bodyId, room)};
    if (m_weapon && seePlayer)
    {
        if (m_frameCounter % 60 == 0 && inReach(player->getPosition()))
        {
            entityHandler::getInstance().createProjectile(getPosition(), getRotation());
        }
    }
}



bool rangedEnemy::inReach(const b2Vec2& target) const
{
    const auto distance { b2Distance(this->getPosition(), target) };

    return distance <= m_attackRange;
}

void rangedEnemy::equipWeapon(const b2WorldId worldId)
{
    // Create and spawn the weapon
    m_weapon = std::make_unique<Weapon>(10, "../../assets/Arrow_Sprite.png");

    // Get enemy position and spawn weapon nearby
    b2Vec2 enemyPos = getPosition();
    b2Vec2 worldAnchor { enemyPos.x + 0.3f, enemyPos.y + 0.9f };
    m_weapon->Spawn(worldId, worldAnchor);

    // Create joint configuration
    b2RevoluteJointDef jointDef = b2DefaultRevoluteJointDef();
    jointDef.bodyIdA = m_bodyId;
    jointDef.bodyIdB = m_weapon->m_bodyId;
    jointDef.collideConnected = false;


    // Set anchor points (right hand of enemy)
    jointDef.localAnchorA = b2Body_GetLocalPoint(m_bodyId, worldAnchor);

    worldAnchor = { m_weapon->getPosition().x, m_weapon->getPosition().y + 0.9f };
    jointDef.localAnchorB = b2Body_GetLocalPoint(m_weapon->m_bodyId, worldAnchor);

    // Configure joint limits and motor
    jointDef.enableLimit = true;
    jointDef.lowerAngle = -0.5 * PI;
    jointDef.upperAngle = 0.5 * PI;

    jointDef.referenceAngle = 180.f;

    jointDef.enableMotor = true;
    jointDef.motorSpeed = 0.0f;
    jointDef.maxMotorTorque = 20.0f;

    // Create joint
    m_weaponJoint = b2CreateRevoluteJoint(worldId, &jointDef);
}

void rangedEnemy::render(sf::RenderWindow& window)
{
    MovableEntity::render(window);
    if (m_weapon)
    {
        this->m_weapon->render(window);
    }
}

void rangedEnemy::Despawn()
{
    MovableEntity::Despawn();
    if (m_weapon)
        m_weapon->Despawn();
}
