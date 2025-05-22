//
// Created by pat on 5/15/25.
//

#include "Enemy.h"

#include "../../staticEntities/Experience.h"
#include <vector>

#include "meleeEnemy.h"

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

void Enemy::drop(std::vector<Experience>& experiences, b2Vec2 startPos)
{
    if (m_currentHp <= 0)
    {
        Experience &&exp{m_experience, "../../assets/experience_drop.png", 0, 0, 32, 32};
        exp.setPositionStart(startPos);
        experiences.push_back(std::move(exp));
        std::cout << "Enemy::drop: Dropped " << m_experience << " experience!" << std::endl;
    }
}

Enemy::~Enemy()
{
    if (bm_isSpawned)
    {
        Despawn();
    }
}

Enemy::Enemy(std::string _texturePath, int _textureTopPos, int _textureLeftPos, int _textureWidth, int _textureHeigth,
             float _scale, int damage, int experience, int maxHp, int currentHp) :
             MovableEntity(_texturePath, _textureTopPos, _textureLeftPos, _textureWidth, _textureHeigth, _scale),
             m_damage { damage }, m_experience { experience }, m_currentHp { currentHp }, m_maxHp { maxHp } {

}
