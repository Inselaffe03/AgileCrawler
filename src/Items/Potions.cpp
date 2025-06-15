#include "Potions.h"

#include <utility>
#include "Item.h"
#include "../entityHandler.h"

Potions::Potions(const Items _id, std::string name, const int maxStackSize, const int textureTopPos,
                 const int textureLeftPos, const int textureWidth, const int textureHeight, const int price,
                 const int _duration, std::vector<Effects> m_effects) : Item(_id, std::move(name), maxStackSize,
                                                                             textureTopPos, textureLeftPos,
                                                                             textureWidth, textureHeight, price,
                                                                             POTION),
                                                                        duration(_duration) //Duration can be 0
{
    this->m_effects.insert(this->m_effects.end(), m_effects.begin(), m_effects.end());
}

std::string Potions::getAdditionalDisplayInfo()
{
    if (duration <= 0)
    {
        return "Dauer: Instant"; // No duration for instant potions
    }
    return "Dauer: " + std::to_string(duration) + " Sekunden";
}

bool Potions::applyPotionEffect()
{
    for (auto& effect: m_effects)
    {
        auto& currentEffects {entityHandler::getInstance().getPlayer()->m_currentEffects};
        if (std::find(currentEffects.begin(), currentEffects.end(), effect) == currentEffects.end())
        {
            currentEffects.emplace_back(effect);
        }else
        {
            return false;
        }
    }

    return true;
}
