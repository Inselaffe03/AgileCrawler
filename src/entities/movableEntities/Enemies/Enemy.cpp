//
// Created by pat on 5/15/25.
//

#include "Enemy.h"

b2Vec2 Enemy::findPlayerPos(const Player player) const
{
    return player.getPosition();
}

void Enemy::updateRot(const b2Vec2& playerPos)
{
    b2Vec2 relativePos = { (playerPos.x - getPosition().x) * PPM, (playerPos.y - getPosition().y) * PPM };
    float rotation = atan2(relativePos.y, relativePos.x);
    setRotation(b2MakeRot(rotation + PI / 2));
}
