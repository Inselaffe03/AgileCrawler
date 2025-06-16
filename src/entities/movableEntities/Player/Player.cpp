#include "Player.h"
#include "../../../Settings/AudioManager.h"
#include "imgui-SFML.h"
#include "../../../Items/Item.h"
#include "../../../Items/ItemFactory.h"
#include "../../../Items/RangedWeapons.h"

using namespace Entity;

Player::Player(int _hp, int _hpMax, int _xp, const std::string& texturePath) : MovableEntity(texturePath, 0, 0, 128, 128, 1.5f),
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
    inventory.getSlot(4).setItem(ItemFactory::createItem(Items::InstantHealPotion));
    inventory.getSlot(4).setAmount(2);
    inventory.getSlot(5).setItem(ItemFactory::createItem(Items::RegenerationPotion));
    inventory.getSlot(5).setAmount(2);
    inventory.getSlot(0).setItem(ItemFactory::createItem(Items::GreenStaff));
    inventory.getSlot(0).setAmount(1);
    inventory.getSlot(6).setItem(ItemFactory::createItem(Items::AdvancedRedStaff));
    inventory.getSlot(6).setAmount(1);
}

void Player::damage(const int damage) {
    hp -= damage;
    onHit(damage);

    AudioManager::getInstance().playSound("player_hit");

    if (hp <= 0)
        AudioManager::getInstance().playSound("player_death");
}

void Player::equipItem(const b2WorldId worldId, const std::shared_ptr<Item>& item)
{
    if (nullptr == item)
    {
        m_equipedItem = nullptr;
        return;
    }

    const float itemScale {item->type == POTION || item->type == AMMO ? 0.5f : 1.f};
    m_equipedItem = std::make_unique<EquipedItem>(
        item,
        itemScale
    );

    b2Transform playerTransform = b2Body_GetTransform(m_bodyId);

    const b2Vec2 localPlayerRightHand = { -1.f, 0.6f }; // players right hand
    b2Vec2 worldHandPosition = b2TransformPoint(playerTransform, localPlayerRightHand);

    m_equipedItem->Spawn(worldId, worldHandPosition, b2_kinematicBody);

    if (m_equipedItem) {
        b2Vec2 weaponLocalAnchor = {0.0f, 0.9f}; // swords pommel (schwertknauf)
        m_equipedItem->m_jointToOwner.localAnchorA = localPlayerRightHand; // Player's local anchor
        m_equipedItem->m_jointToOwner.localAnchorB = weaponLocalAnchor; // Weapon's local anchor1
    }
}

void Player::update(float deltaTime)
{
    if (auto * rangedWeapon = dynamic_cast<RangedWeapons*>(m_equipedItem.get()))
    {
        rangedWeapon->update(deltaTime);
        m_equipedItem->m_sprite.setTextureRect(rangedWeapon->currentBowRect());
    }
    if (m_equipedItem)
    {
        m_equipedItem->update(this->getRotation(), this->getPosition());
    }
}

void Player::renderEffects(sf::RenderWindow& window) const
{
    constexpr float marginLeft{10.f};
    constexpr float marginTop{40.f};
    constexpr float spacing{25.f};

    float currentY = marginTop;

    sf::Text effectText;
    effectText.setFont(font);
    effectText.setCharacterSize(16);
    effectText.setFillColor(sf::Color::White);

    for (const auto& effect : m_currentEffects)
    {
        effectText.setString(effect.effectName + ": " + std::to_string(effect.duration) + "s");
        effectText.setPosition(marginLeft, currentY);
        window.draw(effectText);

        currentY += spacing;
    }

}

void Player::render(sf::RenderWindow& window)
{
    m_frameCounter++;

    MovableEntity::render(window);
    if (m_equipedItem)
    {
        this->m_equipedItem->render(window);
    }

    renderEffects(window);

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
    constexpr float heartSpacing{10.f};
    constexpr float marginLeft{WINDOW_WIDTH / 2 - 130};
    constexpr float marginTop{750.f};

    constexpr float x{marginLeft};
    const float y{marginTop};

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

void Player::updateEffects()
{
    m_effectFrameCounter++;
    if (m_effectFrameCounter < FPS)
        return;
    m_effectFrameCounter = 0;

    for (Effects& effect: m_currentEffects)
    {
        switch (effect.m_effectType)
        {
            case effectType::REGENERATION:
                hp += effect.m_amount;
                if (hp > hpMax)
                    hp = hpMax;
                break;
            case effectType::MANA_REGENERATION:
                // TODO mana will be implemented in Sprint 4
                break;
            case effectType::INSTANT_HEAL:
                hp += effect.m_amount;
                if (hp > hpMax)
                    hp = hpMax;
                break;
        }
        effect.duration--;
    }

    // Remove effects that expired
    m_currentEffects.erase(
        std::remove_if(m_currentEffects.begin(), m_currentEffects.end(),
                       [](const Effects& e) { return e.duration <= 0; }),
        m_currentEffects.end());
}

bool Player::hasEffect(const effectType effectType) const
{
    return std::any_of(
        m_currentEffects.begin(),
        m_currentEffects.end(),
        [&](const Effects& e)
        {
            return e.m_effectType == effectType;
        }
    );
}

void Player::increaseTraits(std::string trait, int requiredExp)
{
    if (m_level * 10 > m_xpAmount)
       return;
    if (trait == "Strength")
    {
        m_traits.at(trait)++;
        setDamage(getDamage() + 10);
    }
    else if (trait == "Dexterity")
    {
        if (getSpeed() == m_maxSpeed)
        {
            return;
        }
        m_traits.at(trait)++;
        setSpeed(getSpeed() + 0.5f);
    }
    else if (trait == "Vigor")
    {
        m_traits.at(trait)++;
        setHp(50 + getHp());
        setHpMax(50 + getHpMax());
    }
    else if (trait == "Charisma")
    {
        if (m_traits.at(trait) == 25)
        {
            return;
        }
        m_traits.at(trait)++;
    }
    m_level++;
    m_xpAmount -= requiredExp; // Subtract the required experience for the next level
}

void Entity::Player::renderTraits(sf::RenderWindow &window, int leftPos, int topPos) {
    // render background
    sf::RectangleShape background;
    background.setSize(sf::Vector2f(200, 300));
    background.setPosition(leftPos, topPos);
    background.setFillColor(sf::Color(190, 190, 190));
    background.setOutlineThickness(20.f);
    background.setOutlineColor(sf::Color::White);
    window.draw(background);

    renderText(
            window,
            leftPos + 10,
            topPos + 10,
            "Lvl: " + std::to_string(m_level) +
            "\nHP: " + std::to_string(hp) + "/" + std::to_string(hpMax) +
            "\nXP: " + std::to_string(m_xpAmount) +
            "\nGold: " + std::to_string(inventory.getGold()) +
            "\nTraits:" +
            "\n - Strength:" + std::to_string(m_traits.at("Strength")) +
            "\n - Dexterity:" + std::to_string(m_traits.at("Dexterity")) +
            "\n - Vigor:" + std::to_string(m_traits.at("Vigor")) +
            "\n - Charisma:" + std::to_string(m_traits.at("Charisma"))
    );
}

void Player::renderText(sf::RenderWindow &window, int leftPos, int topPos, std::string text) {
    sf::Font font;
    font.loadFromFile("../../assets/fonts/arial.ttf");

    sf::Text label;
    label.setFont(font);
    label.setString(text);
    label.setCharacterSize(16);
    label.setFillColor(sf::Color::Black);
    label.setPosition(leftPos, topPos);

    window.draw(label);
}

EquipedItem *Player::getActiveWeapon() const{
    if (m_equipedItem)
        return m_equipedItem.get();
    return nullptr;
}