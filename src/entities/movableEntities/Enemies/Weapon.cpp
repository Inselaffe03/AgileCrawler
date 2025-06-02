//
// Created by pat on 5/27/25.
//

#include "Weapon.h"

using namespace Entity;

Weapon::Weapon(int _damage)
        :MovableEntity("../../assets/sword.png", 0, 0, 20, 92, 1), m_damage { _damage}
{
}

void Weapon::attack(const float impulse)
{
    b2Body_ApplyAngularImpulse(this->m_bodyId, impulse, false);
}
