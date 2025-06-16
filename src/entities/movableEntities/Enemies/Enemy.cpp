//
// Created by pat on 5/15/25.
//

#include "Enemy.h"
#include "../../../entityHandler.h"
#include "../../../Settings/AudioManager.h"

using namespace Entity;
namespace
{
    auto makeRot(b2Vec2 from, b2Vec2 to)
    {
        b2Vec2 relativePos = { (to.x - from.x) * PPM, (to.y - from.y) * PPM };
        float rotation = atan2(relativePos.y, relativePos.x);
        return b2MakeRot(rotation + PI + PI / 2);
    }
}
void Enemy::update(float deltaTime)
{

    if (m_nextMovement != b2Vec2_zero && !m_haveSeen)
    {
        auto target = m_nextMovement;
        setRotation(makeRot(this->getPosition(), target));
    }
    else if (m_haveSeen)
    {
       auto target = entityHandler::getInstance().getPlayer()->getPosition();
        setRotation(makeRot(this->getPosition(), target));

    }
    MovableEntity::update(deltaTime);
}

void Enemy::updateEffects()
{
    m_effectFrameCounter++;
    if (m_effectFrameCounter < FPS)
        return;
    m_effectFrameCounter = 0;

    for (Effects& effect: m_currentEffects)
    {
        switch (effect.m_effectType)
        {
            case effectType::REGENERATION:
                m_currentHp += effect.m_amount;
                if (m_currentHp > m_maxHp)
                    m_currentHp = m_maxHp;
                break;
            case effectType::INSTANT_HEAL:
                m_currentHp += effect.m_amount;
                if (m_currentHp > m_maxHp)
                    m_currentHp = m_maxHp;
                break;
            case effectType::POISON:
                onHit(effect.m_amount);
                m_currentHp -= effect.m_amount;
        }
        effect.duration--;
    }

    // Remove effects that expired
    m_currentEffects.erase(
        std::remove_if(m_currentEffects.begin(), m_currentEffects.end(),
                       [](const Effects& e) { return e.duration <= 0; }),
        m_currentEffects.end());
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

    if (hasEffect(effectType::LIFE_STEAL))
    {
        const auto player = entityHandler::getInstance().getPlayer();
        const int healAmount = static_cast<int>(damage * 0.2f);

        player->setHp(player->getHp() + healAmount);
        if (player->getHp() > player->getHpMax())
            player->setHp(player->getHpMax());
    }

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