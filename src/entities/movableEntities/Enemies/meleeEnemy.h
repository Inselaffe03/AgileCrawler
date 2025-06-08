//
// Created by pat on 5/15/25.
//

#ifndef MELEEENEMY_H
#define MELEEENEMY_H

#include <memory>

#include "Enemy.h"
#include "Weapon.h"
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

        ///
        /// @param player
        /// @param worldId
        /// attack the player with the weapon
        void doAttack(Player *player, const b2WorldId& worldId, Room& room) override;

        const Weapon *getWeapon() const { return m_weapon.get(); }


    private:
        ///
        /// @param target
        /// moves the enemy towards the target position
        void move(const b2Vec2& target, Room& room);

        ///
        /// @param target
        /// @return true if the target is in reach to the target
        bool inReach(const b2Vec2& target) const;

        b2JointId m_weaponJoint;
        int m_frameCounter { 0 };
        std::unique_ptr<Entity::Weapon> m_weapon;
        std::vector<b2Vec2> m_path;
    };
}

#endif //MELEEENEMY_H
