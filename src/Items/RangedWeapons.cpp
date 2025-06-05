#include "RangedWeapons.h"
#include "Item.h"

RangedWeapons::RangedWeapons(const Items _id, const int damage, const float velocity): Weapons(_id, damage),
    velocity(velocity)
{
};

std::string RangedWeapons::getAdditionalDisplayInfo()
{
    return "Damage: " + std::to_string(getDamage()) + "\n" + "Projectile Velocity: " +
           std::to_string(velocity); // Display damage and projectile velocity
}
