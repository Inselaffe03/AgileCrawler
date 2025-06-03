#ifndef MELEEWEAPON_H
#define MELEEWEAPON_H

#include "Weapons.h"

class MeleeWeapon : public Weapons
{
public:
    MeleeWeapon() = delete;

    MeleeWeapon(int _id, int damage, float range);

    const float range { 0.f }; // Range of the sword
};

#endif
