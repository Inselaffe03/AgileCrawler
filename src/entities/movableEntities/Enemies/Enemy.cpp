//
// Created by pat on 5/15/25.
//

#include "Enemy.h"

#include "../../staticEntities/Experience/Experience.h"
#include <vector>
using namespace Entity::Enemy;

b2Vec2 Enemy::findPlayerPos(const Player& player) const
{
    return player.getPosition();
}

void Enemy::updateRot(const b2Vec2& target)
{
    b2Vec2 relativePos = { (target.x - getPosition().x) * PPM, (target.y - getPosition().y) * PPM };
    float rotation = atan2(relativePos.y, relativePos.x);
    setRotation(b2MakeRot(rotation + PI + PI / 2));
}

void Enemy::drop(std::vector<Experience>& experiences, b2Vec2 startPos)
{
    if (m_currentHp <= 0)
    {
        Experience &&exp{m_experience, "../../assets/Expierence_Points.png", 0, 0, 52, 52};
        exp.setPositionStart(startPos);
        experiences.push_back(std::move(exp));
        std::cout << "Enemy::drop: Dropped " << m_experience << " experience!" << std::endl;
    }
}

