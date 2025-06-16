#ifndef EFFECTS_H
#define EFFECTS_H
#include <string>

enum class effectType
{
    NONE = 0, //No effect
    THORNS, //Reflects a percentage of damage back to the attacker
    POISON, //Deals damage over time to the target
    RESISTANCE, //Reduces incoming damage by a percentage
    LUCK, //Chance for more items in chests
    REGENERATION, //Regenerates health over time
    INSTANT_HEAL, //Instantly restores some health
    EXTRA_DAMAGE, //Some extra damage to the target
    MANA_REGENERATION, //Regenerates mana over time
    LIFE_STEAL, //Restores health based on a percentage of damage dealt
};

enum class amountType
{
    PERCENTAGE,
    CONSTANT,
};

class Effects
{
    friend class Item; // Allows Item to access private members
public:
    effectType m_effectType;
    amountType m_amountType;
    std::string effectName;
    int m_amount;
    int duration;

    Effects(effectType effect, amountType amount, int amountValue, int durationValue);

    Effects();

    bool operator==(const Effects& other) const
    {
        return this->m_effectType == other.m_effectType;
    }
};


#endif
