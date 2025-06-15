//
// Created by pat on 5/15/25.
//

#include "rangedEnemy.h"

#include <optional>

#include "AStarPathfinder.h"
#include "rayCasting.h"
#include "../../../entityHandler.h"
using namespace Entity;

void rangedEnemy::moveToPathTarget(Room& room)
{
    if (m_path.empty() || m_currentPathIndex >= static_cast<int>(m_path.size()))
    {
        setLinearVelocity(0.f, 0.f);
        m_hasRandomTarget = false;
        return;
    }

    m_nextMovement = m_path[m_currentPathIndex];
    b2Vec2 targetPos = m_path[m_currentPathIndex];
    b2Vec2 currentPos = getPosition();
    b2Vec2 direction = targetPos - currentPos;

    float distance = b2Distance(currentPos, targetPos);
    if (distance < 0.2f)
    {
        ++m_currentPathIndex;
        return;
    }


    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    if (length > 0.0001f)
    {
        direction.x /= length;
        direction.y /= length;
    }


    setLinearVelocity(direction.x * m_movementSpeed, direction.y * m_movementSpeed);
}

void rangedEnemy::doAttack(Player *player, const b2WorldId& worldId, Room& room)
{
    ++m_frameCounter;
    --m_astarCooldownCounter;
    m_wanderCooldown++;

    auto rayStart = this->getPosition();
    auto s = b2Vec2 { -getRotation().s, getRotation().c };
    auto rayEnd = rayStart + s * m_attackRange * 5;

    bool hitPlayer = performRaycastAndCheckHit(rayStart, rayEnd, player->m_bodyId, room);

    if (hitPlayer || m_haveSeen)
    {
        m_haveSeen = true;
        m_hasRandomTarget = false;

        if (m_astarCooldownCounter <= 0)
        {
            auto [sx, sy] = room.getTilePosition(getPosition());
            auto [gx, gy] = room.getTilePosition(player->getPosition());

            auto rawPath = AStarPathfinding(sx, sy, gx, gy, room);
            m_path.clear();
            for (const auto& tilePos: rawPath)
            {
                int tileX = static_cast<int>(tilePos.x);
                int tileY = static_cast<int>(tilePos.y);
                m_path.push_back(room.getPositionInMeters(tileX, tileY));
            }


            m_currentPathIndex = 1;
            m_astarCooldownCounter = 30;
        }
    }
    else
    {
        // Random movement if player not seen
        static std::mt19937 rng(static_cast<unsigned>(std::time(nullptr))); // Initialising random number generator
        std::uniform_int_distribution<int> randX(0, room.room_width); // Area for X
        std::uniform_int_distribution<int> randY(0, room.room_height); // rea for Y


        int randomX = randX(rng);
        int randomY = randY(rng);


        // Loop Look only for Valid tiles (value 0) in the room layout
        do
        {
            randomX = randX(rng);
            randomY = randY(rng);
        }
        while (room.room_layout[randomY][randomX] != 0);


        auto randVec = room.getPositionInMeters(randomX, randomY);
        auto [sx, sy] = room.getTilePosition(getPosition());


        if (m_hasRandomTarget == false || m_wanderCooldown > 500)
        {
            m_wanderCooldown = 0;
            auto rawPath = AStarPathfinding(sx, sy, randomX, randomY, room);
            m_path.clear();

            for (const auto& tilePos: rawPath)
            {
                int tileX = static_cast<int>(tilePos.x);
                int tileY = static_cast<int>(tilePos.y);
                m_path.push_back(room.getPositionInMeters(tileX, tileY));

                m_path = { getPosition(), randVec };
                m_currentPathIndex = 1;
                m_hasRandomTarget = true;
            }
        }
    }

    if (!inReach(player->getPosition()) || !hitPlayer)
    {
        moveToPathTarget(room);
    }
    else
    {
        this->setLinearVelocity(0.f, 0.f);
    }

    if (hitPlayer && m_frameCounter % 180 == 0)
    {
        m_frameCounter = 0;
        entityHandler::getInstance().createProjectile(getPosition(), getRotation());
    }
}


bool rangedEnemy::inReach(const b2Vec2& target) const
{
    const auto distance { b2Distance(this->getPosition(), target) };

    return distance <= m_attackRange;
}


void rangedEnemy::render(sf::RenderWindow& window)
{
    MovableEntity::render(window);
}

void rangedEnemy::Despawn()
{
    MovableEntity::Despawn();
}
