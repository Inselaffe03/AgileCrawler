#include "MeleeWeapon.h"
#include "Item.h"

MeleeWeapon::MeleeWeapon(const Items _id, const int damage, const float range): Weapons(_id, damage),
                                                                              range(range)
{
};
