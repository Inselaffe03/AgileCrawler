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
        Weapon(int _damage);
        void attack(const float impulse);

        int getDamage(){ return m_damage;}
        void setDamage(int damage){m_damage = damage;}

    private:
        int m_damage;
        b2RevoluteJointDef m_jointToOwner;

    };
}


#endif //WEAPON_H
