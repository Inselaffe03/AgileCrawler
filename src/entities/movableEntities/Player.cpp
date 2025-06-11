#include "Player.h"
#include "imgui-SFML.h"
#include "../../Items/Item.h"
#include "../../Items/ItemFactory.h"

using namespace Entity;

Player::Player(int _hp, int _hpMax, int _xp) : MovableEntity("../../assets/Char_Barb_Sprite.png", 0, 0, 128, 128, 1.5f),
                                               hp(_hp), hpMax(_hpMax), m_xpAmount(_xp), inventory(10, 5, INVENTORY_TYPES::PLAYER_INVENTORY)
{
    heartTexture.loadFromFile("../../assets/heart.png");
    font.loadFromFile("../../assets/fonts/arial.ttf");

    // TODO switch to not default items in inventory
    inventory.getSlot(0).setItem(ItemFactory::createItem(Items::BroadSword));
    inventory.getSlot(0).setAmount(1);
    inventory.getSlot(1).setItem(ItemFactory::createItem(Items::Crossbow));
    inventory.getSlot(1).setAmount(1);
    inventory.getSlot(2).setItem(ItemFactory::createItem(Items::Arrow));
    inventory.getSlot(2).setAmount(2);
    inventory.getSlot(3).setItem(ItemFactory::createItem(Items::SquareMetalShield));
    inventory.getSlot(3).setAmount(1);
    inventory.getSlot(4).setItem(ItemFactory::createItem(Items::RegenerationPotion));
    inventory.getSlot(4).setAmount(2);
}

void Player::damage(const int damage)
{
    hp -= damage;
    onHit(damage);
}

void Player::render(sf::RenderWindow& window)
{
    MovableEntity::render(window);

    // Heart Icon
    sf::Sprite heartSprite;
    heartSprite.setTexture(heartTexture);
    heartSprite.setScale(0.5f, 0.5f);

    // HP Text
    sf::Text hpText;
    hpText.setFont(font);
    hpText.setCharacterSize(28);
    hpText.setFillColor(sf::Color::Red);
    hpText.setStyle(sf::Text::Bold);
    hpText.setString(std::to_string(hp) + "/" + std::to_string(hpMax));

    // Positioning
    constexpr float heartSpacing { 10.f };
    constexpr float marginLeft { WINDOW_WIDTH / 2 - 130 };
    constexpr float marginTop { 750.f };

    constexpr float x { marginLeft };
    const float y { marginTop };

    heartSprite.setPosition(x, y);
    hpText.setPosition(x + heartSprite.getGlobalBounds().width + heartSpacing,
                       y + heartSprite.getGlobalBounds().height / 2.f - hpText.getLocalBounds().height);

    window.draw(heartSprite);
    window.draw(hpText);
}

int Player::getHp()
{
    return hp;
}

void Player::setHp(int _hp)
{
    hp = _hp;
}

int Player::getHpMax()
{
    return hpMax;
}

void Player::setHpMax(int _hpMax)
{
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
