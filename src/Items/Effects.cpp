#include "Effects.h"


Effects::Effects(const effectType effect, const amountType amount, const int amountValue, const int durationValue)
    : m_effectType(effect), m_amountType(amount), m_amount(amountValue), duration(durationValue)
{
    switch (m_effectType)
    {
        case effectType::REGENERATION:
            effectName = "Regeneration";
            break;
        case effectType::INSTANT_HEAL:
            effectName = "Instant Heal";
            break;
        case effectType::MANA_REGENERATION:
            effectName = "Mana Regeneration";
            break;
        case effectType::EXTRA_DAMAGE:
            effectName = "Extra Damage";
            break;
        case effectType::LIFE_STEAL:
            effectName = "Life Steal";
            break;
        case effectType::THORNS:
            effectName = "Thorns";
            break;
        case effectType::POISON:
            effectName = "Poison";
            break;
        case effectType::RESISTANCE:
            effectName = "Resistance";
            break;
        case effectType::LUCK:
            effectName = "Luck";
            break;
    }
}

Effects::Effects()
    : m_effectType(effectType::NONE), m_amountType(amountType::CONSTANT), m_amount(0), duration(0)
{
}
