//
// Created by pat on 5/15/25.
//

#include "Enemy.h"

#include "../../staticEntities/Experience.h"
#include <vector>

b2Vec2 Enemy::findPlayerPos(const Player& player) const
{
    return player.getPosition();
}

void Enemy::updateRot(const b2Vec2& playerPos)
{
    b2Vec2 relativePos = { (playerPos.x - getPosition().x) * PPM, (playerPos.y - getPosition().y) * PPM };
    float rotation = atan2(relativePos.y, relativePos.x);
    setRotation(b2MakeRot(rotation + PI / 2));
}

void Enemy::drop(sf::RenderWindow& window, std::vector<Experience>& experiences)
{
    if (m_currentHp <= 0)
    {
        Experience exp(m_experience, "../../assets/experience_drop.png", 0, 0, 32, 32);
        experiences.push_back(exp);
    }
}
