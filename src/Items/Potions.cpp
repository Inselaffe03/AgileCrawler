#include "Potions.h"
#include "Item.h"

Potions::Potions(const Items _id, const int _duration) : Item(_id), duration(_duration) //Potions with duration
{
}

Potions::Potions(const Items _id) : Item(_id) //Instant potions
{
}

std::string Potions::getAdditionalDisplayInfo()
{
    if (duration <= 0)
    {
        return "Dauer: Instant"; // No duration for instant potions
    }
    return "Dauer: " + std::to_string(duration) + " Sekunden";
}
