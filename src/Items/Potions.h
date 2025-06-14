#ifndef POTIONS_H
#define POTIONS_H

#include "Item.h"

class Potions final : public Item
{
public:
    Potions(Items _id, std::string name, int maxStackSize, int textureTopPos, int textureLeftPos, int textureWidth,
            int textureHeight, int price, int _duration);

    std::string getAdditionalDisplayInfo() override;

    const int duration { 0 }; // Duration of the potion effect in seconds
};


#endif
