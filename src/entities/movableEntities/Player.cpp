#include "Player.h"

Player::Player() :
        MovableEntity("../../assets/Char_Barb_Sprite.png", 0, 0, 32, 32, 2, 2) {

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
