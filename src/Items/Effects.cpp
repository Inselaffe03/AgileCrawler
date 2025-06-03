#include "Effects.h"


Effects::Effects(const effectType effect, const amountType amount, const int amountValue)
    : m_effectType(effect), m_amountType(amount), m_amount(amountValue)
{
}

Effects::Effects()
    : m_effectType(effectType::NONE), m_amountType(amountType::CONSTANT), m_amount(0)
{
}
