//
// Created by patrik on 5/31/25.
//

#include "collisionHandler.h"
#include <box2d/box2d.h>
#include "entityHandler.h"
#include <SFML/Graphics.hpp>

#include "entities/movableEntities/Enemies/meleeEnemy.h"
#include "entities/movableEntities/Player/barbarPlayer.h"

using namespace Entity;

void collisionHandler::handleCollision(const b2WorldId& world)
{
    b2ContactEvents contactEvents = b2World_GetContactEvents(world);
    for (int i = 0; i < contactEvents.beginCount; ++i)
    {
        b2ContactBeginTouchEvent *beginEvent = contactEvents.beginEvents + i;
        const auto userDataA { b2Shape_GetUserData(beginEvent->shapeIdA) };
        const auto userDataB { b2Shape_GetUserData(beginEvent->shapeIdB) };

        const void *otherUserData = nullptr;
        bool playerInvolved = false;
        auto player = entityHandler::getInstance().getPlayer();
        if (userDataA == player)
        {
            otherUserData = userDataB;
            playerInvolved = true;
        }
        else if (userDataB == player)
        {
            otherUserData = userDataA;
            playerInvolved = true;
        }


        if (playerInvolved && otherUserData != nullptr)
            handlePlayerCollision(otherUserData, beginEvent->shapeIdA, beginEvent->shapeIdB);
        else
            handleEnemyCollision(beginEvent->shapeIdA, beginEvent->shapeIdB);
    }
}

void collisionHandler::handlePlayerCollision(const void *otherUserData, b2ShapeId shapeIdA, b2ShapeId shapeIdB)
{
    for (auto& enemy: entityHandler::getInstance().getEnemies())
    {
        if (auto meleeEnemy = dynamic_cast<Entity::meleeEnemy *>(enemy.get()))
        {
            if (otherUserData == meleeEnemy->getWeapon() && meleeEnemy->getWeapon()->bm_isSpawned)
            {
                entityHandler::getInstance().getPlayer()->damage(meleeEnemy->getWeapon()->getDamage());
                break;
            }
        }
    }

    auto userDataA { b2Shape_GetUserData(shapeIdA) };
    auto userDataB { b2Shape_GetUserData(shapeIdB) };
    for (auto& projectile: entityHandler::getInstance().getProjectiles())
    {
        if (userDataA == projectile.get() || userDataB == projectile.get())
        {
                if (userDataA == entityHandler::getInstance().getPlayer() || userDataB == entityHandler::getInstance().getPlayer())
                {
                    entityHandler::getInstance().getPlayer()->damage(projectile->getDamage());
                    break;
                }

        }
    }

    for (auto& experience: entityHandler::getInstance().getExperience())
    {
        if (otherUserData == experience.get())
        {
            entityHandler::getInstance().getPlayer()->addExp(experience->getExp());
            entityHandler::getInstance().createFadingText(
                std::to_string(experience->getExp()),
                sf::Vector2f(experience->getPosition().x * PPM, experience->getPosition().y * PPM), sf::Color::Yellow
            );
            experience->Despawn();
            entityHandler::getInstance().removeExperience(experience.get());
            break;
        }
    }

    for (auto& projectile: entityHandler::getInstance().getProjectiles())
    {
        if (otherUserData == projectile.get())
        {
            std::cout << "Player hit by projectile" << std::endl;
        }
    }
}

void collisionHandler::handleEnemyCollision(b2ShapeId shapeIdA, b2ShapeId shapeIdB)
{
    auto userDataA { b2Shape_GetUserData(shapeIdA) };
    auto userDataB { b2Shape_GetUserData(shapeIdB) };

    for (auto& projectile: entityHandler::getInstance().getProjectiles())
    {
        if (userDataA == projectile.get() || userDataB == projectile.get())
        {
            // Enemy hit by projectile
            for (auto& enemy: entityHandler::getInstance().getEnemies())
            {
                if (userDataA == enemy.get() || userDataB == enemy.get())
                {
                    enemy.get()->onHit(projectile->getDamage());
                    break;
                }
            }
        }
    }

    auto barbarPlayer { dynamic_cast<Entity::barbarPlayer *>(entityHandler::getInstance().getPlayer()) };
    if (!barbarPlayer)
    {
       return;
    }

    auto playerWeapon {barbarPlayer->getWeapon()};
    if (!playerWeapon)
    {
        return;
    }

    for (auto& enemy: entityHandler::getInstance().getEnemies())
    {
        if (userDataA == playerWeapon || userDataB == playerWeapon)
        {
            // Player's weapon hit an enemy
            if (userDataA == enemy.get() || userDataB == enemy.get())
            {
                enemy->onHit(playerWeapon->getDamage());
                barbarPlayer->sleepWeapon();
                break;
            }
        }
    }
}