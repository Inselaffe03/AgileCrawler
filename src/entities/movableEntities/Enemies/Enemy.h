//
// Created by pat on 5/15/25.
//

#ifndef ENEMY_H
#define ENEMY_H

#include <string>
#include "../MovableEntity.h"
#include "../Player.h"
#include <utility>
#include "../../staticEntities/Experience/Experience.h"

namespace Entity::Enemy
{
    class Enemy : public MovableEntity
    {
    public:
        Enemy() = delete;

        Enemy(std::string _texturePath, int _textureTopPos, int _textureLeftPos, int _textureWidth,
              int _textureHeigth, float _scale, int damage, int experience, int maxHp, int currentHp, float attackRange,
              float movementSpeed): MovableEntity(std::move(_texturePath), _textureTopPos, _textureLeftPos, _textureWidth,
                                                  _textureHeigth, _scale), m_damage { damage }, m_experience { experience },
                                    m_maxHp { maxHp }, m_currentHp { currentHp }, m_attackRange { attackRange },
                                    m_movementSpeed { movementSpeed }
        {
        }

        ~Enemy() = default;

        b2Vec2 findPlayerPos(const Player& player) const;

        void updateRot(const b2Vec2& target);

        void drop(std::vector<Experience>& experiences, b2Vec2 startPos);

        virtual void doAttack(Player& player) = 0;

        virtual void move(const b2Vec2& target) = 0;

        void damage(const int damage, std::vector<FadingText>& fadingTexts)
        {
            m_currentHp -= damage;
            fadingTexts.emplace_back(
                std::to_string(damage),
                sf::Vector2f(getPosition().x * PPM, (getPosition().y * PPM) - m_sprite.getGlobalBounds().height),
                sf::Color::Red
            );
        }

        /*get and setter*/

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

    protected:
        int m_currentHp;
        int m_maxHp;
        int m_damage;
        int m_experience;

        float m_attackRange;
        float m_movementSpeed;
    };
}

#endif //ENEMY_H
