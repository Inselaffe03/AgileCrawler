#include "Player.h"

Player::Player() :
        MovableEntity("../../assets/testsprite_player.png", 0, 0, 82, 34){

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

