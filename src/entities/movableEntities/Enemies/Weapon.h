//
// Created by pat on 5/27/25.
//

#ifndef WEAPON_H
#define WEAPON_H
#include "../MovableEntity.h"

namespace Entity
{
    class Weapon : public MovableEntity{
    public:
        ///
        /// @param _damage
        Weapon(int _damage);

        ///
        /// @param impulse moves the weapon in the direction of the impulse
        void attack(const float impulse);

        ///
        /// @return the damage of the weapon
        int getDamage()const { return m_damage;}

        ///
        /// @param damage sets the damage of the weapon
        void setDamage(int damage){m_damage = damage;}

    private:
        int m_damage;
        b2RevoluteJointDef m_jointToOwner;

    };
}


#endif //WEAPON_H
