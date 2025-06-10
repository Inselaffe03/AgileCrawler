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
    bool performRayCastOnSegments(const b2Vec2& rayOrigin, const b2Vec2& rayEnd, Room& room,
                                  const b2CastOutput& playerHitOutput) // Pass player's hit output
    {
        for (auto roomSegmentShapeId: room.
             m_segmentShapes) // Assuming m_segmentShapes contains b2ShapeId of relevant shapes/bodies
        {
            auto roomBody = b2Shape_GetBody(roomSegmentShapeId);
            b2Transform segmentBodyTransform = b2Body_GetTransform(roomBody);
            b2Vec2 localRayOrigin = b2InvTransformPoint(segmentBodyTransform, rayOrigin);
            b2Vec2 localRayEnd = b2InvTransformPoint(segmentBodyTransform, rayEnd);
            b2Vec2 localRayDirection = localRayEnd - localRayOrigin;

            b2RayCastInput input = { 0 };
            input.origin = localRayOrigin;
            input.translation = localRayDirection;
            input.maxFraction = 1.0f; // Raycast along the full potential path

            int shapeCount = b2Body_GetShapeCount(roomBody);
            if (shapeCount == 0)
            {
                continue;
            }
            std::vector<b2ShapeId> shapeIds(shapeCount);
            int returnCount = b2Body_GetShapes(roomBody, shapeIds.data(), shapeCount);

            for (int i = 0; i < returnCount; ++i)
            {
                b2ShapeId shapeId = shapeIds[i];

                if (b2Shape_GetType(shapeId) == b2_segmentShape)
                {
                    b2Segment segment = b2Shape_GetSegment(shapeId);
                    // The input ray is already in the local space of the body (segmentBodyTransform)
                    // b2Shape_GetSegment gives segment points also in local space of the body.
                    b2CastOutput segmentHitResult = b2RayCastSegment(&input, &segment, false);
                    if (segmentHitResult.hit)
                    {
                        // Compare fractions: if segment is hit at a smaller fraction than the player,
                        // it means the segment is closer.
                        if (segmentHitResult.fraction < playerHitOutput.fraction)
                        {
                            return false; // Obstruction found closer than the player
                        }
                    }
                }
            }
        }
        // If all segments checked and no closer obstruction found
        return true;
    }

    // Modified to return true if hit, false otherwise
    bool performRaycastAndCheckHit(const b2Vec2& rayOrigin, const b2Vec2& rayEnd, const b2BodyId& playerBodyId,
                                   Room& room)
    {
        b2Transform playerTransform = b2Body_GetTransform(playerBodyId);
        b2Vec2 localRayOrigin = b2InvTransformPoint(playerTransform, rayOrigin);
        b2Vec2 localRayEnd = b2InvTransformPoint(playerTransform, rayEnd);
        b2Vec2 localRayDirection = localRayEnd - localRayOrigin;

        b2RayCastInput input = { 0 };
        input.origin = localRayOrigin;
        input.translation = localRayDirection;
        input.maxFraction = 1.0f;

        int shapeCount = b2Body_GetShapeCount(playerBodyId);
        if (shapeCount == 0)
        {
            // std::cout << "Player body has no shapes to raycast against." << std::endl;
            return false;
        }
        // Using std::vector for safety over VLA
        std::vector<b2ShapeId> shapeIds(shapeCount);
        int returnCount = b2Body_GetShapes(playerBodyId, shapeIds.data(), shapeCount);

        for (int i = 0; i < returnCount; ++i)
        {
            b2ShapeId shapeId = shapeIds[i];

            if (b2Shape_GetType(shapeId) == b2_polygonShape)
            {
                b2Polygon polygon = b2Shape_GetPolygon(shapeId);
                b2CastOutput output = b2RayCastPolygon(&input, &polygon);
                if (output.hit)
                {
                    if (performRayCastOnSegments(rayOrigin, rayEnd, room, output))
                    {
                        std::cout << "Ray hit the player" << std::endl;
                        return true;
                    }
                }
            }
        }

        return false;
    }
} // end anonymous namespace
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
            getPositionInMeters(
                path[1].x, path[1].y); // get the position in meters based on the room's tile system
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
    m_debugRayStart = this->getPosition(); // Enemy's current position
    auto s = b2Vec2 { -getRotation().s, getRotation().c }; // FOV direction
    m_debugRayEnd = m_debugRayStart + s * m_attackRange * 5;// FOV-Richtung
    m_drawDebugRay = true;                 // Enable drawing for this frame/until disabled

    // Perform the raycast
    static bool haveSeen {false};
    bool hitPlayer = performRaycastAndCheckHit(m_debugRayStart, m_debugRayEnd, player->m_bodyId, room);
    if (hitPlayer || haveSeen)
    {
        move(player->getPosition(), room);
        haveSeen = true;
    }
    m_debugRayColor = hitPlayer ? sf::Color::Green : sf::Color::Red; // Green if hit, Red if miss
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
    if (m_drawDebugRay)
    {
        // Ensure PPM is defined and accessible (e.g. from Constants.h)
        // extern const float PPM; // Or however it's defined

        sf::Vertex line[] = {
        sf::Vertex(sf::Vector2f(m_debugRayStart.x * PPM, m_debugRayStart.y * PPM), m_debugRayColor),
        sf::Vertex(sf::Vector2f(m_debugRayEnd.x * PPM, m_debugRayEnd.y * PPM), m_debugRayColor)
        };
        window.draw(line, 2, sf::Lines);

        // Optional: To draw the ray only for one frame after doAttack, set m_drawDebugRay = false; here.
        // If you want it to persist as long as the enemy is trying to attack, manage its state in doAttack or update.
    }
}

void meleeEnemy::Despawn()
{
    MovableEntity::Despawn();
    if (m_weapon)
        m_weapon->Despawn();
}
