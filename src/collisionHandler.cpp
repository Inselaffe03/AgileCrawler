//
// Created by patrik on 5/31/25.
//

#include "collisionHandler.h"
#include <box2d/box2d.h>
#include "entityHandler.h"
#include <SFML/Graphics.hpp>

#include "entities/movableEntities/Enemies/meleeEnemy.h"

using namespace Entity;

void collisionHandler::handleCollision(const b2WorldId& world, entityHandler& entityHandler)
{
    b2ContactEvents contactEvents = b2World_GetContactEvents(world);
    auto player_ptr = entityHandler.getPlayer(); // Assuming getPlayer() returns Player*

    for (int i = 0; i < contactEvents.beginCount; ++i)
    {
        b2ContactBeginTouchEvent *beginEvent = contactEvents.beginEvents + i;
        auto userDataA { b2Shape_GetUserData(beginEvent->shapeIdA) };
        auto userDataB { b2Shape_GetUserData(beginEvent->shapeIdB) };

        void *otherUserData = nullptr;
        bool playerInvolved = false;

        if (userDataA == player_ptr)
        {
            otherUserData = userDataB;
            playerInvolved = true;
        }
        else if (userDataB == player_ptr)
        {
            otherUserData = userDataA;
            playerInvolved = true;
        }

        if (playerInvolved)
        {
            for (auto& enemy: entityHandler.getEnemies())
            {
                Entity::meleeEnemy *meleeEnemy = dynamic_cast<Entity::meleeEnemy *>(enemy.get());

                if (meleeEnemy)
                {
                    if (meleeEnemy->m_weapon && otherUserData == meleeEnemy->m_weapon.get())
                    {
                        player_ptr->onHit(meleeEnemy->m_weapon->getDamage());
                        break;
                    }
                }
            }

            for ( auto& experience: entityHandler.getExperience() )
            {
                if (otherUserData == experience.get()){

                    player_ptr->addExp(experience->getExp());
                    entityHandler.createFadingText(
                        std::to_string(experience->getExp()),
                        sf::Vector2f(experience->getPosition().x * PPM, experience->getPosition().y * PPM), sf::Color::Yellow
                    );
                    experience->Despawn();
                    entityHandler.removeExperience(experience.get());
                }
            }
        }
    }
}
