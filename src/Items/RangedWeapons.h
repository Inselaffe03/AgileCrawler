#ifndef RANGEDWEAPONS_H
#define RANGEDWEAPONS_H

#include "Weapons.h"

class RangedWeapons final : public Weapons
{
public:
    RangedWeapons() = delete;

    RangedWeapons(Items _id, std::string name, int maxStackSize, int textureTopPos, int textureLeftPos,
                  int textureWidth,
                  int textureHeight, int price, int damage, float _velocity);

    std::string getAdditionalDisplayInfo() override;

    const float velocity { 0.f }; // Velocity of the projectile
};


#endif
