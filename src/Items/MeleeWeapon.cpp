#include "MeleeWeapon.h"
#include "Item.h"
#include <iomanip>
#include <sstream>

MeleeWeapon::MeleeWeapon(const Items _id, std::string name, const int maxStackSize, const int textureTopPos,
                         const int textureLeftPos, const int textureWidth, const int textureHeight, const int price,
                         const int damage, const float range) : Weapons(_id, std::move(name), maxStackSize,
                                                                        textureTopPos, textureLeftPos, textureWidth,
                                                                        textureHeight, price, damage, MELEEWEAPON), range(range)
{
}

std::string MeleeWeapon::getAdditionalDisplayInfo()
{
    std::stringstream ss;
    ss << "Damage: " << getDamage() << "\n" << "Range: "
       << std::fixed << std::setprecision(1) << range; //Display only one decimal space
    return ss.str();
}
