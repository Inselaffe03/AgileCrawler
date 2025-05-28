#include "Player.h"

using namespace Entity;
Player::Player(int _hp, int _hpMax, int _xp) :
        MovableEntity("../../assets/Char_Barb_Sprite.png", 0, 0, 128, 128, 1.5f),
        hp(_hp), hpMax(_hpMax), m_xpAmount(_xp) {

}

void Player::damage(const int damage, std::vector<FadingText>& fadingTexts)
{
    hp -= damage;
    fadingTexts.emplace_back(
        std::to_string(damage),
        sf::Vector2f(getPosition().x * PPM, getPosition().y * PPM),
        sf::Color::Red
    );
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

