#ifndef RANGEDWEAPONS_H
#define RANGEDWEAPONS_H

#include "Weapons.h"

class RangedWeapons final : public Weapons
{
public:
    RangedWeapons() = delete;

    RangedWeapons(Items _id, int damage, float velocity);

    std::string getAdditionalDisplayInfo() override;

    const float velocity { 0.f }; // Velocity of the projectile
};


#endif
