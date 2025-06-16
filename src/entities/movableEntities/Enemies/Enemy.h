//
// Created by pat on 5/15/25.
//

#ifndef ENEMY_H
#define ENEMY_H

#include <string>
#include "../Player/Player.h"
#include "../../../Room.h"
#include "../../staticEntities/Experience/Experience.h"
#include "../../../Items/Item.h"

namespace Entity
{
    enum ENEMY_TYPE {
        MELEE,
        RANGED,
    };

    class Enemy : public MovableEntity
    {
    public:
        Enemy() = delete;

        Enemy(int damage, int experience, int maxHp, int currentHp, float attackRange,
              float movementSpeed, ENEMY_TYPE enemyType): MovableEntity("../../assets/Skeleton_Enemy.png", 0, 0, 128, 128, 1.5f),
                                    m_damage { damage }, m_experience { experience },
                                    m_maxHp { maxHp }, m_currentHp { currentHp }, m_attackRange { attackRange },
                                    m_movementSpeed { movementSpeed }, m_enemyType {enemyType}
        {
        }

        ~Enemy() = default;

        ///
        /// @param target
        /// update the enemy's position and rotation towards the target
        /// @param deltaTime
        void update(float deltaTime) override;

        ///
        /// update the enemy's current effects
        void updateEffects() override;

        ///
        /// @param expPos
        /// drops experience at expPos
        void drop(b2Vec2 expPos);

        virtual void doAttack(Player* player, const b2WorldId& worldId, Room& room) = 0;

        void onHit(int damage);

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
        void setDropItems(std::vector<std::shared_ptr<Item>>& _dropItems, std::vector<int>& _amounts);
        b2Vec2 getNextMovement() const {return m_nextMovement;}
        void setNextMovement(b2Vec2 nextMovement) {m_nextMovement = nextMovement;}

        ENEMY_TYPE getEnemyType() {return m_enemyType;}
    protected:
        int m_currentHp;
        int m_maxHp;
        int m_damage;
        int m_experience;

        ENEMY_TYPE m_enemyType;
        float m_attackRange;
        float m_movementSpeed;

        std::vector<std::shared_ptr<Item> > dropItems;
        std::vector<int> dropItemAmounts;
        bool m_haveSeen{false};
        b2Vec2 m_nextMovement {b2Vec2_zero};
    };
}


#endif //ENEMY_H
