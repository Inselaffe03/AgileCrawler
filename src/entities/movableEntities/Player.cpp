#include "Player.h"

using namespace Entity;
Player::Player(int _hp, int _hpMax, int _xp) :
        MovableEntity("../../assets/Char_Barb_Sprite.png", 0, 0, 128, 128, 1.5f),
        hp(_hp), hpMax(_hpMax), m_xpAmount(_xp) {

}

int Player::getHp() {
    return hp;
}

void Player::setHp(int _hp) {
    hp = _hp;
}

int Player::getHpMax() {
    return hpMax;
}

void Player::setHpMax(int _hpMax) {
    hpMax = _hpMax;
}

void Player::addExp(int _exp)
{
    m_xpAmount += _exp;
}

void Player::increaseTraits(std::string trait)
{
    if (m_level * 10 > m_xpAmount)
       return;
    m_traits.at(trait)++;
    m_level++;
    m_xpAmount -= (m_level * 10)-10; // Subtract the required experience for the next level
}
