#include "Effects.h"


Effects::Effects(const effectType effect, const amountType amount, const int amountValue, const int durationValue)
    : m_effectType(effect), m_amountType(amount), m_amount(amountValue), duration(durationValue)
{
}

Effects::Effects()
    : m_effectType(effectType::NONE), m_amountType(amountType::CONSTANT), m_amount(0), duration(0)
{
}
