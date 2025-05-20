//
// Created by pat on 5/15/25.
//

#include "meleeEnemy.h"

void meleeEnemy::doAttack()
{
    std::cout << "Melee attack!" << std::endl;

    //auto target { findPlayerPos( /*EINE INSTANZ vom player*/) };
    //moving towards the player
    //if inReach(target) swing sword
}

void meleeEnemy::move(const b2Vec2& target)
{

    if (inReach(target))
    {
        setLinearVelocity(0.0f, 0.0f);
        std::cout << "inReach" << std::endl;
        return;
    }

    b2Vec2 direction { getPosition().x - target.x, getPosition().y - target.y };
    float length = sqrt(direction.x * direction.x + direction.y * direction.y);

    if (length > 0)
    {
        direction.x /= length;
        direction.y /= length;
    }

    setLinearVelocity(direction.x * -m_movementSpeed, direction.y * -m_movementSpeed);
}

bool meleeEnemy::inReach(const b2Vec2& target)
{
    auto distance { b2Distance(this->getPosition(), target) };

    return distance <= m_attackRange;
}

void meleeEnemy::update(const Player& player)
{
    MovableEntity::update();
    b2Vec2 target { findPlayerPos(player) };
    move(target);

    if (inReach(target))
    {
        doAttack();
    }
}
