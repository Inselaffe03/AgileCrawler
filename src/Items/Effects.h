#ifndef EFFECTS_H
#define EFFECTS_H

enum class effectType
{
    NONE = 0, //No effect
    THORNS, //Reflects a percentage of damage back to the attacker
    POISON, //Deals damage over time to the target
    RESISTANCE, //Reduces incoming damage by a percentage
    LUCK, //Chance for more items in chests / loot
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
    Effects(effectType effect, amountType amount, int amountValue);

    Effects();

private:
    effectType m_effectType;
    amountType m_amountType;
    int m_amount;
};


#endif
