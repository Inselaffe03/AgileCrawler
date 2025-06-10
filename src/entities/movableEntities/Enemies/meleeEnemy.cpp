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

b2CastOutput b2AABB_RayCast( b2AABB a, b2Vec2 p1, b2Vec2 p2 )
{
        b2CastOutput output = { 0 };

        float tmin = -FLT_MAX;
        float tmax = FLT_MAX;

        b2Vec2 p = p1;
        b2Vec2 d = b2Sub( p2, p1 );
        b2Vec2 absD = b2Abs( d );

        b2Vec2 normal = b2Vec2_zero;

        // x-coordinate
        if ( absD.x < FLT_EPSILON )
        {
            // parallel
            if ( p.x < a.lowerBound.x || a.upperBound.x < p.x )
            {
                return output;
            }
        }
        else
        {
            float inv_d = 1.0f / d.x;
            float t1 = ( a.lowerBound.x - p.x ) * inv_d;
            float t2 = ( a.upperBound.x - p.x ) * inv_d;

            // Sign of the normal vector.
            float s = -1.0f;

            if ( t1 > t2 )
            {
                float tmp = t1;
                t1 = t2;
                t2 = tmp;
                s = 1.0f;
            }

            // Push the min up
            if ( t1 > tmin )
            {
                normal.y = 0.0f;
                normal.x = s;
                tmin = t1;
            }

            // Pull the max down
            tmax = b2MinFloat( tmax, t2 );

            if ( tmin > tmax )
            {
                return output;
            }
        }

        // y-coordinate
        if ( absD.y < FLT_EPSILON )
        {
            // parallel
            if ( p.y < a.lowerBound.y || a.upperBound.y < p.y )
            {
                return output;
            }
        }
        else
        {
            float inv_d = 1.0f / d.y;
            float t1 = ( a.lowerBound.y - p.y ) * inv_d;
            float t2 = ( a.upperBound.y - p.y ) * inv_d;

            // Sign of the normal vector.
            float s = -1.0f;

            if ( t1 > t2 )
            {
                float tmp = t1;
                t1 = t2;
                t2 = tmp;
                s = 1.0f;
            }

            // Push the min up
            if ( t1 > tmin )
            {
                normal.x = 0.0f;
                normal.y = s;
                tmin = t1;
            }

            // Pull the max down
            tmax = b2MinFloat( tmax, t2 );

            if ( tmin > tmax )
            {
                return output;
            }
        }

        // Does the ray start inside the box?
        // Does the ray intersect beyond the max fraction?
        if ( tmin < 0.0f || 1.0f < tmin )
        {
            return output;
        }

        // Intersection.
        output.fraction = tmin;
        output.normal = normal;
        output.point = b2Lerp( p1, p2, tmin );
        output.hit = true;
        return output;
    }
       bool checkIfRayCastHitsOther(const b2CastOutput& playerRayOutput, Room& room, const b2Vec2& worldRayOrigin, const b2Vec2& worldRayEnd)
    {
        b2Vec2 worldRayDirection = worldRayEnd - worldRayOrigin;
        if (b2LengthSquared(worldRayDirection) < 0.01f) {
            // Ray is zero length, cannot hit anything further.
            // If player was hit at fraction 0, it means enemy and player are at same spot.
            // Consider path clear in this edge case if playerRayOutput.hit is true.
            return true;
        }

        // Use room's actual dimensions
        for (int i = 0; i < room.room_height; ++i)
        {
            for (int j = 0; j < room.room_width; ++j)
            {
                if (room.room_layout[i][j] == 1) // Wall tile
                {
                    b2Vec2 wallCenterPos = room.getPositionInMeters(j, i);
                    float halfTileSizeMeters = (TILE_SIZE * PPM) * 0.5f;
                    b2Vec2 wallHalfExtents = { halfTileSizeMeters, halfTileSizeMeters };

                    b2AABB wallAABB;
                    wallAABB.lowerBound = wallCenterPos - wallHalfExtents;
                    wallAABB.upperBound = wallCenterPos + wallHalfExtents;

                    // Define the ray segment from enemy to the player hit point
                    b2Vec2 rayStartPoint = worldRayOrigin;
                    // The point on the player that was hit by the ray
                    b2Vec2 rayEndPointLimitedByPlayerHit = worldRayOrigin + playerRayOutput.fraction * worldRayDirection;

                    // Call b2AABB_RayCast with the AABB, ray start, and ray end (limited by player hit)
                    // Assuming b2AABB_RayCast(b2AABB a, b2Vec2 p1, b2Vec2 p2) returns b2CastOutput
                    b2CastOutput wallHitOutput = b2AABB_RayCast(wallAABB, rayStartPoint, rayEndPointLimitedByPlayerHit);
                    if (wallHitOutput.hit)
                    {
                        // The ray segment (enemy to player_hit_point) intersects this wall's AABB.
                        // This means the wall obstructs the view to the player.
                        return false; // Path is NOT clear
                    }
                }
            }
        }
        // No wall was found to obstruct the ray segment to the player.
        return true; // Path IS clear
    }


    // Modified to return true if hit, false otherwise
    bool performRaycastAndCheckHit(const b2Vec2& rayOrigin, const b2Vec2& rayEnd, const b2BodyId& playerBodyId, Room& room)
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
                if (output.hit && checkIfRayCastHitsOther(output, room, rayOrigin, rayEnd))
                {
                    std::cout << "Ray hit the player (Polygon) at local point: ("
                            << output.point.x << ", " << output.point.y << ")" << std::endl;
                    return true;
                }
            }
            else if (b2Shape_GetType(shapeId) == b2_circleShape)
            {
                b2Circle circle = b2Shape_GetCircle(shapeId);
                b2CastOutput output = b2RayCastCircle(&input, &circle);
                if (output.hit)
                {
                    std::cout << "Ray hit the player (Circle) at local point: ("
                            << output.point.x << ", " << output.point.y << ")" << std::endl;
                    return true;
                }
            }
        }
        // std::cout << "Ray did not hit the player." << std::endl;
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
    m_debugRayStart = this->getPosition(); // Enemy's current position
    auto s = b2Vec2 { -getRotation().s, getRotation().c }; // FOV direction
    m_debugRayEnd = m_debugRayStart + s * m_attackRange * 2;// FOV-Richtung
    m_drawDebugRay = true;                 // Enable drawing for this frame/until disabled

    // Perform the raycast
    bool hitPlayer = performRaycastAndCheckHit(m_debugRayStart, m_debugRayEnd, player->m_bodyId, room);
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
