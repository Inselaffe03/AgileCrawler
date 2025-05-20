//
// Created by pat on 5/15/25.
//

#ifndef ENEMY_H
#define ENEMY_H

#include <string>
#include "../MovableEntity.h"
#include "../Player.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include "../../staticEntities/Experience.h"

class Enemy : public MovableEntity
{
public:
    using MovableEntity::MovableEntity;

    void setCurrentHp(int hp)
    {
        m_currentHp = hp;
    }

    int getCurrentHp() const
    {
        return m_currentHp;
    }

    void setMaxHp(int hp)
    {
        m_maxHp = hp;
    }

    int getMaxHp() const
    {
        return m_maxHp;
    }

    b2Vec2 findPlayerPos(const Player& player) const;
    void updateRot(const b2Vec2& playerPos);
    void drop(sf::RenderWindow& window, std::vector<Experience>& experiences);
    virtual void doAttack() = 0;

protected:
    int m_currentHp { 100 };
    int m_maxHp { 100 };
    int m_damage;
    int m_experience;
};


#endif //ENEMY_H
