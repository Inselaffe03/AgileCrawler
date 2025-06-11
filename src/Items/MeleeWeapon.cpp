#include "MeleeWeapon.h"
#include "Item.h"

MeleeWeapon::MeleeWeapon(const Items _id, std::string name, const int maxStackSize, const int textureTopPos,
                         const int textureLeftPos, const int textureWidth, const int textureHeight, const int price,
                         const int damage, const float range) : Weapons(_id, std::move(name), maxStackSize,
                                                                        textureTopPos, textureLeftPos, textureWidth,
                                                                        textureHeight, price, damage), range(range)
{
}

std::string MeleeWeapon::getAdditionalDisplayInfo()
{
    return "Damage: " + std::to_string(getDamage()) + "\n" + "Range: " +
           std::to_string(range); // Display damage and range
}
