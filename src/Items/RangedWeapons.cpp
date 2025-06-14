#include "RangedWeapons.h"
#include "Item.h"
#include <iomanip>
#include <sstream>

RangedWeapons::RangedWeapons(const Items _id, std::string name, const int maxStackSize, const int textureTopPos,
                             const int textureLeftPos, const int textureWidth, const int textureHeight, const int price,
                             const int damage, const float _velocity) : Weapons(_id, std::move(name), maxStackSize,
                                                                            textureTopPos, textureLeftPos, textureWidth,
                                                                            textureHeight, price, damage, RANGEDWEAPON),
                                                                        velocity(_velocity)
{
}

std::string RangedWeapons::getAdditionalDisplayInfo()
{
    std::stringstream ss;
    ss << "Damage: " << getDamage() << "\n" << "Range: "
       << std::fixed << std::setprecision(1) << velocity; // Display damage and projectile velocity with only one decimal space
    return ss.str();
}
