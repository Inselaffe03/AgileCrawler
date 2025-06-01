//
// Created by pat on 5/15/25.
//

#ifndef MELEEENEMY_H
#define MELEEENEMY_H

#include <memory>

#include "Enemy.h"
#include "Weapon.h"
#include "../../../../cmake-build-debug/_deps/box2d-src/src/joint.h"

namespace Entity
{
    class meleeEnemy : public Enemy{
    public:
        using Enemy::Enemy;
        ~meleeEnemy() = default;

        void equipWeapon(b2WorldId worldId);

        void render(sf::RenderWindow& window);

        void doAttack(Player& player) override;

        void doAttack(Player *player, const b2WorldId& worldId);

        std::unique_ptr<Entity::Weapon> m_weapon;

    private:
        void move(const b2Vec2& target) override;

        bool inReach(const b2Vec2& target) const;

        b2JointId m_weaponJoint;
        int m_frameCounter { 0 };
    };
}

#endif //MELEEENEMY_H
