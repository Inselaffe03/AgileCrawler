#include "RangedWeapons.h"
#include "Item.h"

RangedWeapons::RangedWeapons(const Items _id, const int damage, const float velocity): Weapons(_id, damage),
    velocity(velocity)
{
};
