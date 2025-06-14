//
// Created by pat on 5/15/25.
//

#ifndef MELEEENEMY_H
#define MELEEENEMY_H

#include <memory>
#include <vector>
#include "Enemy.h"
#include "EquipedItem.h"
#include "../../../Room.h"

namespace Entity
{
    class meleeEnemy : public Enemy
    {
    public:
        using Enemy::Enemy;
        ~meleeEnemy() = default;

        ///aaaa
        /// @param worldId
        /// equip the weapon to the enemy
        void equipWeapon(b2WorldId worldId);

        ///
        /// @param window
        /// renders the enemy and its weapon
        void render(sf::RenderWindow& window);

        void Despawn() override;
        void doAttack(Player *player, const b2WorldId& worldId, Room& room) override;
        const EquipedItem *getWeapon() const { return m_weapon.get(); }

    private:

        void moveToPathTarget(Room& room);
        bool inReach(const b2Vec2& target) const;

        b2JointId m_weaponJoint;
        int m_frameCounter { 0 };

        std::unique_ptr<Entity::EquipedItem> m_weapon;

        std::vector<b2Vec2> m_path;
        bool m_hasRandomTarget {false};
        int m_currentPathIndex { 1 }; // skip [0] = current position
        int m_astarCooldownCounter { 0 };
        int m_wanderCooldown { 0 };
    };
}

#endif // MELEEENEMY_H
