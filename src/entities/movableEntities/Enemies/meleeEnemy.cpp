//
// Created by pat on 5/15/25.
//

#include "meleeEnemy.h"
using namespace Entity::Enemy;

void meleeEnemy::move(const b2Vec2& target)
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

void meleeEnemy::doAttack()
{
    //auto target { findPlayerPos( /*EINE INSTANZ vom player*/) };
    //moving towards the player
    //if inReach(target) swing sword
}

bool meleeEnemy::inReach(const b2Vec2& target) const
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


