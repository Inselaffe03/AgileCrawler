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
            // Iterate through all enemies to see if 'otherUserData' is a weapon of a meleeEnemy
            for (auto& enemy: entityHandler.getEnemies()) // enemy_smart_ptr is likely std::unique_ptr<Enemy>
            {
                // Attempt to cast the base Enemy pointer to a meleeEnemy pointer
                Entity::meleeEnemy *meleeEnemy = dynamic_cast<Entity::meleeEnemy *>(enemy.get());

                // Check if the cast was successful (i.e., if this enemy is indeed a meleeEnemy)
                if (meleeEnemy)
                {
                    // Now we know melee_enemy_ptr is a valid meleeEnemy.
                    // Check if it has a weapon and if that weapon is the 'otherUserData'.
                    if (meleeEnemy->m_weapon && otherUserData == meleeEnemy->m_weapon.get())
                    {
                        player_ptr->onHit(meleeEnemy->m_weapon->getDamage());
                        // Depending on your game logic, you might want to 'return' or 'break' here.
                        // For this example, we'll break the inner loop as we've identified the collision.
                        break;
                    }
                }
            }

            // If the collision involves the player and a static entity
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
