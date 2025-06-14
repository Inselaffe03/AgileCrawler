#ifndef RANGEDENEMY_H
#define RANGEDENEMY_H

#include <memory>

#include "Enemy.h"
#include "Weapon.h"

namespace Entity
{
    class rangedEnemy : public Enemy{
    public:
        using Enemy::Enemy;

        ~rangedEnemy() = default;

        ///aaaa
        /// @param worldId
        /// equip the weapon to the enemy
        void equipWeapon(b2WorldId worldId);

        ///
        /// @param window
        /// renders the enemy and its weapon
        void render(sf::RenderWindow& window);

        ///
        /// @param player
        ///
        void doAttack(Player* player, const b2WorldId& worldId, Room& room) override;
        void Despawn() override;

        const Weapon* getWeapon() const { return m_weapon.get(); }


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
    };
}

#endif //RANGEDENEMY_H
