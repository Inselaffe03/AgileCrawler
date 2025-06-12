//
// Created by pat on 5/15/25.
//

#include "meleeEnemy.h"

#include "AStarPathfinder.h"
#include "../../../Room.h"
#include "../../../Constants.h"
#include "rayCasting.h"
using namespace Entity;
void meleeEnemy::move(const b2Vec2& target, Room& room)
{
    if (inReach(target))
    {
        setLinearVelocity(0.0f, 0.0f);
        return;
    }
    auto [startX, startY] = room.getTilePosition(this->getPosition());
    auto [goalX, goalY] = room.getTilePosition(target);

    auto path { AStarPathfinding(startX, startY, goalX, goalY, room) };


    // Debug output for path

    if (path.empty())
    {
        setLinearVelocity(0.0f, 0.0f);
        return;
    }
    if (path.empty())
    {
        setLinearVelocity(0.0f, 0.0f);
        return;
    }
    b2Vec2 nextPosition = room.
            getPositionInMeters(
                path[1].x, path[1].y); // get the position in meters based on the room's tile system
    setNextMovement(nextPosition);
    b2Vec2 direction = nextPosition - getPosition();
    float length = sqrt(direction.x * direction.x + direction.y * direction.y);

    if (length > 0)
    {
        direction.x /= length;
        direction.y /= length;
    }


    setLinearVelocity(direction.x * m_movementSpeed, direction.y * m_movementSpeed);
}

void meleeEnemy::doAttack(Player *player, const b2WorldId& worldId, Room& room)
{
    auto rayStart = this->getPosition(); // Enemy's current position
    auto s = b2Vec2 { -getRotation().s, getRotation().c }; // FOV direction
    auto rayEnd = rayStart + s * m_attackRange * 5;// FOV-Richtung

    // Perform the raycast
    bool hitPlayer = performRaycastAndCheckHit(rayStart, rayEnd, player->m_bodyId, room);
    if (hitPlayer || m_haveSeen)
    {
        move(player->getPosition(), room);
        m_haveSeen = true;
    }
    else
    {
        //move randomly in the room
        std::srand(std::time({})); // use current time as seed for random generator
        int randX {rand()};
        int randY {rand()};
        randX %= 21;
        randY %= 31;
        auto randVec {room.getPositionInMeters(randX,randY)};
        move(randVec, room);
    }
    if (!m_weapon && inReach(player->getPosition()))
    {
        equipWeapon(worldId);
    }

    if (m_weapon)
    {
        if (m_frameCounter % 60 == 0 && inReach(player->getPosition()))
        {
            b2RevoluteJoint_EnableMotor(m_weaponJoint, true);
            if (b2RevoluteJoint_GetAngle(m_weaponJoint) <= -0.45 * PI)
                m_weapon->attack(20);
            else if (b2RevoluteJoint_GetAngle(m_weaponJoint) >= 0.45 * PI)
                m_weapon->attack(-20);
        }
    }
}


bool meleeEnemy::inReach(const b2Vec2& target) const
{
    const auto distance { b2Distance(this->getPosition(), target) };

    return distance <= m_attackRange;
}

void meleeEnemy::equipWeapon(const b2WorldId worldId)
{
    // Create and spawn the weapon
    m_weapon = std::make_unique<Weapon>(10);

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

void meleeEnemy::render(sf::RenderWindow& window)
{
    MovableEntity::render(window);
    if (m_weapon)
    {
        this->m_weapon->render(window);
    }
}

void meleeEnemy::Despawn()
{
    MovableEntity::Despawn();
    if (m_weapon)
        m_weapon->Despawn();
}
