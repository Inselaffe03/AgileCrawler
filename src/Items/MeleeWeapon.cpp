#include "MeleeWeapon.h"


MeleeWeapon::MeleeWeapon(const int _id, const int damage, const float range): Weapons(_id, damage),
                                                                              range(range)
{
};
