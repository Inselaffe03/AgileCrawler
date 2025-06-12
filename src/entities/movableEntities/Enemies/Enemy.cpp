//
// Created by pat on 5/15/25.
//

#include "Enemy.h"
#include "../../../entityHandler.h"
#include "../../../Settings/AudioManager.h"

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
        entityHandler::getInstance().createItemContainer(CONTAINER_TYPE::LOOTBAG, 3, 1, expPos, dropItems, dropItemAmounts);
    }
}

void Enemy::onHit(int damage)
{

    m_currentHp -= damage;
    MovableEntity::onHit(damage);

    AudioManager::getInstance().playSound("enemy_hit");

    if (m_currentHp <= 0)
        AudioManager::getInstance().playSound("enemy_death");

}

void Enemy::setDropItems(std::vector<std::shared_ptr<Item>>& _dropItems, std::vector<int>& _amounts)
{
    // dropItems.clear();
    // dropItems.reserve(_dropItems.size());
    // for (auto& item: _dropItems)
    // {
    //     dropItems.push_back(std::make_shared<Item>(std::move(item)));
    // }
    dropItems = std::move(_dropItems);
    dropItemAmounts = std::move(_amounts);
}


