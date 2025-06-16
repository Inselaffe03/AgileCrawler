#ifndef STAFFWEAPONS_H
#define STAFFWEAPONS_H

#include "Weapons.h"

class StaffWeapons final : public Weapons
{
public:
    StaffWeapons() = delete;

    StaffWeapons(Items _id, std::string name, int maxStackSize, int textureTopPos, int textureLeftPos,
                  int textureWidth,
                  int textureHeight, int price, int damage, float _velocity, std::vector<Effects> m_effects);

    std::string getAdditionalDisplayInfo() override;

    void doAttack() override;

    const float velocity { 0.f }; // Velocity of the projectile
    std::string m_projectileTexturePath;
};


#endif //STAFFWEAPONS_H
