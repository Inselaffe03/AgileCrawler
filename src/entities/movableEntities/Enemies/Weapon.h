//
// Created by pat on 5/27/25.
//

#ifndef WEAPON_H
#define WEAPON_H
#include "../MovableEntity.h"

namespace Entity
{
    class Weapon : public MovableEntity
    {
    public:
        ///
        /// @param _damage
        Weapon(int _damage, std::string _texturepath);

        ///
        /// @param impulse moves the weapon in the direction of the impulse
        void attack(const float impulse);

        ///
        /// @return the damage of the weapon
        int getDamage() const { return m_damage; }

        ///
        /// @param damage sets the damage of the weapon
        void setDamage(int damage) { m_damage = damage; }

        void update(b2Rot playerBodyRotation, b2Vec2 playerPosition);

        b2RevoluteJointDef m_jointToOwner;
    private:
        int m_damage;

    };
}


#endif //WEAPON_H
