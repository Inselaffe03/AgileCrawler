//
// Created by pat on 5/15/25.
//

#include "meleeEnemy.h"

#include "AStarPathfinder.h"
#include "../../../Room.h"
#include "../../../Constants.h"

using namespace Entity;
namespace
{
    void performRaycast(const b2Vec2& rayOrigin, const b2Vec2& rayEnd, const b2BodyId& playerBodyId) {
        // Get the player's transform
        b2Transform playerTransform = b2Body_GetTransform(playerBodyId);

        // Transform the ray into the player's local space
        b2Vec2 localRayOrigin = b2InvTransformPoint(playerTransform, rayOrigin);
        b2Vec2 localRayEnd = b2InvTransformPoint(playerTransform, rayEnd);
        b2Vec2 localRayDirection = localRayEnd - localRayOrigin;

        // Prepare the raycast input
        b2RayCastInput input = {0};
        input.origin = localRayOrigin;
        input.translation = localRayDirection;
        input.maxFraction = 1.0f;

        // Get the player's shapes
        int shapeCount = b2Body_GetShapeCount(playerBodyId);
        b2ShapeId shapeIds[shapeCount];
        int returnCount = b2Body_GetShapes(playerBodyId, shapeIds, shapeCount);

        for (int i = 0; i < returnCount; ++i) {
            b2ShapeId shapeId = shapeIds[i];
            b2Polygon polygon = b2Shape_GetPolygon(shapeId);

            // Perform the raycast
            b2CastOutput output = b2RayCastPolygon(&input, &polygon);
            if (output.hit) {
                std::cout << "Ray hit the player at local point: ("
                          << output.point.x << ", " << output.point.y << ")" << std::endl;
                return;
            }
        }

        std::cout << "Ray did not hit the player." << std::endl;
    }
}
void meleeEnemy::move(const b2Vec2& target, Room& room)
{
    if (inReach(target))
    {
        setLinearVelocity(0.0f, 0.0f);
        return;
    }
    // Debug output
    auto [startX, startY] = room.getTilePosition(this->getPosition());
    auto [goalX, goalY] = room.getTilePosition(target);

    std::cout << "Enemy at (" << startX << "," << startY
            << ") targeting (" << goalX << "," << goalY << ")" << std::endl;
    auto path { AStarPathfinding(startX, startY, goalX, goalY, room) };


    // Debug output for path
    std::cout << "Path found with " << path.size() << " nodes" << std::endl;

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
            getPositionInMeters(path[1].x, path[1].y); // get the position in meters based on the room's tile system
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
    ++m_frameCounter;
    //auto target { findPlayerPos( /*EINE INSTANZ vom player*/) };
    //moving towards the player
    //if inReach(target) swing sword
    b2Vec2 thisPosition = getPosition();


    performRaycast();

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
