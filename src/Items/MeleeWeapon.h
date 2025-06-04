#ifndef MELEEWEAPON_H
#define MELEEWEAPON_H

#include "Weapons.h"

class MeleeWeapon final : public Weapons
{
public:
    MeleeWeapon() = delete;

    MeleeWeapon(Items _id, int damage, float range);

    std::string getAdditionalDisplayInfo() override;

    const float range { 0.f }; // Range of the sword
};

#endif
