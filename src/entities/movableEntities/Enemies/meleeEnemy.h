//
// Created by pat on 5/15/25.
//

#ifndef MELEEENEMY_H
#define MELEEENEMY_H

#include "Enemy.h"

class meleeEnemy : public Enemy
{
public:
    using Enemy::Enemy;
    ~meleeEnemy() override;

    void update(const Player& player);

private:
    void move(const b2Vec2& target);
    void doAttack() override;
    bool inReach(const b2Vec2& target);

    float m_attackRange {3.f};
    float m_movementSpeed {5.0f};
};


#endif //MELEEENEMY_H
