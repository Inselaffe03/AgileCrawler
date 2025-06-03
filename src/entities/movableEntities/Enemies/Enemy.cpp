//
// Created by pat on 5/15/25.
//

#include "Enemy.h"
#include "../../../entityHandler.h"

using namespace Entity;

void Enemy::update(const b2Vec2& target)
{
    b2Vec2 relativePos = { (target.x - getPosition().x) * PPM, (target.y - getPosition().y) * PPM };
    float rotation = atan2(relativePos.y, relativePos.x);
    setRotation(b2MakeRot(rotation + PI + PI / 2));
    MovableEntity::update();
}

void Enemy::drop(b2Vec2 expPos)
{
    if (m_currentHp <= 0)
    {
         std::cout << "Enemy::drop: Dropped " << m_experience << " experience!" << std::endl;
        entityHandler::getInstance().createExperience(expPos, m_experience);
        const ExampleItem item1 {25, "enemyItem1"};
        std::vector<Item> items = {item1};
        entityHandler::getInstance().createItemContainer(CONTAINER_TYPE::LOOTBAG, 1, 1, expPos, dropItems, dropItemAmounts);
    }
}

void Enemy::onHit(int damage)
{

    m_currentHp -= damage;
    MovableEntity::onHit(damage);

}

void Enemy::setDropItems(std::vector<Item> &_dropItems, std::vector<int> &_amounts) {
    dropItems = std::move(_dropItems);
    dropItemAmounts = std::move(_amounts);
}


