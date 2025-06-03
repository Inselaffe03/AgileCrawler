#include "Potions.h"
#include "Item.h"

Potions::Potions(const Items _id, const int _duration) : Item(_id), duration(_duration) //Potions with duration
{
}

Potions::Potions(const Items _id) : Item(_id) //Instant potions
{
}
