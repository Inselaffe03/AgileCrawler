//
// Created by pat on 5/27/25.
//

#include "Weapon.h"

using namespace Entity;

Weapon::Weapon(int _damage)
        :MovableEntity("../../assets/sword.png", 0, 0, 20, 92, 1), m_damage { _damage}
{
}

void Weapon::attack()
{
    b2Body_ApplyAngularImpulse(this->m_bodyId, 0.5f, 0.f);
}
