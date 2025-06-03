#include "RangedWeapons.h"


RangedWeapons::RangedWeapons(const int _id, const int damage, const float velocity): Weapons(_id, damage),
    velocity(velocity)
{
};
