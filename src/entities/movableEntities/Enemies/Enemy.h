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
    Enemy() = delete;

    Enemy(std::string _texturePath, int _textureTopPos, int _textureLeftPos, int _textureWidth,
          int _textureHeigth, int damage, int experience, int maxHp = 100, int currentHp = 100)
        : MovableEntity(_texturePath, _textureTopPos, _textureLeftPos, _textureWidth, _textureHeigth),
          m_damage { damage }, m_experience { experience }, m_currentHp { currentHp }, m_maxHp { maxHp }
    {
    }
    virtual ~Enemy();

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

    void drop(std::vector<Experience>& experiences, b2Vec2 startPos);

    virtual void doAttack() = 0;

protected:
    int m_currentHp;
    int m_maxHp;
    int m_damage;
    int m_experience { 10 };
};


#endif //ENEMY_H
