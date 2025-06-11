#include "RangedWeapons.h"
#include "Item.h"

RangedWeapons::RangedWeapons(const Items _id, std::string name, const int maxStackSize, const int textureTopPos,
                             const int textureLeftPos, const int textureWidth, const int textureHeight, const int price,
                             const int damage, const float _velocity) : Weapons(_id, std::move(name), maxStackSize,
                                                                            textureTopPos, textureLeftPos, textureWidth,
                                                                            textureHeight, price, damage),
                                                                        velocity(_velocity)
{
}

std::string RangedWeapons::getAdditionalDisplayInfo()
{
    return "Damage: " + std::to_string(getDamage()) + "\n" + "Projectile Velocity: " +
           std::to_string(velocity); // Display damage and projectile velocity
}
