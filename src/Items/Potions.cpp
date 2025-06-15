#include "Potions.h"

#include <utility>
#include "Item.h"

Potions::Potions(const Items _id, std::string name, const int maxStackSize, const int textureTopPos,
                 const int textureLeftPos, const int textureWidth, const int textureHeight, const int price,
                 const int _duration) : Item(_id, std::move(name), maxStackSize, textureTopPos, textureLeftPos,
                                             textureWidth, textureHeight, price),
                                        duration(_duration) //Duration can be 0
{
    type = POTION;
}

std::string Potions::getAdditionalDisplayInfo()
{
    if (duration <= 0)
    {
        return "Dauer: Instant"; // No duration for instant potions
    }
    return "Dauer: " + std::to_string(duration) + " Sekunden";
}
