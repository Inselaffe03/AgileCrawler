//
// Created by pat on 5/15/25.
//

#ifndef MELEEENEMY_H
#define MELEEENEMY_H

#include "Enemy.h"

namespace Entity::Enemy
{
    class meleeEnemy : public Enemy
    {
    public:
        using Enemy::Enemy;
        ~meleeEnemy() = default;

        void update(const Player& player);

    private:
        void move(const b2Vec2& target) override;
        void doAttack() override;
        bool inReach(const b2Vec2& target) const;
    };
}

#endif //MELEEENEMY_H
