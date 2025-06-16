#ifndef POTIONS_H
#define POTIONS_H

#include "Item.h"

class Potions final : public Item
{
public:
    Potions(Items _id, std::string name, int maxStackSize, int textureTopPos, int textureLeftPos, int textureWidth,
            int textureHeight, int price, int _duration, std::vector<Effects> m_effects);

    std::string getAdditionalDisplayInfo() override;

    /**
     * @brief Apply its effects to the player.
     * Should be called when the potion is used from the hotbar.
     * Remember to remove one potion from the hotbar after using it.
     * @return true if the potion effect was applied successfully, false otherwise.
     */
    bool applyPotionEffect();

    const int duration { 0 }; // Duration of the potion effect in seconds
};


#endif
