#ifndef RANGEDWEAPONS_H
#define RANGEDWEAPONS_H

#include "Weapons.h"

class RangedWeapons : public Weapons
{
public:
    RangedWeapons() = delete;

    RangedWeapons(Items _id, int damage, float velocity);

    const float velocity { 0.f }; // Velocity of the projectile
};


#endif
