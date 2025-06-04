#include "MeleeWeapon.h"
#include "Item.h"

MeleeWeapon::MeleeWeapon(const Items _id, const int damage, const float range): Weapons(_id, damage),
    range(range)
{
};

std::string MeleeWeapon::getAdditionalDisplayInfo()
{
    return "Damage: " + std::to_string(getDamage()) + "\n" + "Range: " +
           std::to_string(range); // Display damage and range
}
