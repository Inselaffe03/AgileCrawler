//
// Created by pat on 5/15/25.
//

#include "Enemy.h"
#include "../../../entityHandler.h"

using namespace Entity;

b2Vec2 Enemy::findPlayerPos(const Player& player) const
{
    return player.getPosition();
}

void Enemy::update(const b2Vec2& target)
{
    b2Vec2 relativePos = { (target.x - getPosition().x) * PPM, (target.y - getPosition().y) * PPM };
    float rotation = atan2(relativePos.y, relativePos.x);
    setRotation(b2MakeRot(rotation + PI + PI / 2));
    MovableEntity::update();
}

void Enemy::drop(b2Vec2 startPos)
{
    if (m_currentHp <= 0)
    {
        std::cout << "Enemy::drop: Dropped " << m_experience << " experience!" << std::endl;
        entityHandler::getInstance().createExperience(startPos, m_experience);
    }
}


