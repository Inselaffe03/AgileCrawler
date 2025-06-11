#ifndef MELEEWEAPON_H
#define MELEEWEAPON_H

#include "Weapons.h"

class MeleeWeapon final : public Weapons
{
public:
    MeleeWeapon() = delete;

    MeleeWeapon(Items _id, std::string name, int maxStackSize, int textureTopPos, int textureLeftPos, int textureWidth,
                int textureHeight, int price, int damage, float range);

    std::string getAdditionalDisplayInfo() override;

    const float range { 0.f }; // Range of the sword
};

#endif
