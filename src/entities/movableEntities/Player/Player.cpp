#include "Player.h"
#include "../../../Settings/AudioManager.h"
#include "imgui-SFML.h"
#include "../../../Items/Item.h"
#include "../../../Items/ItemFactory.h"
#include "../../../Items/Weapons.h"
#include "../Enemies/Weapon.h"

class MeleeWeapon;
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

    const float itemScale {item->type == POTION ? 0.5f : 1.f};
    m_equipedItem = std::make_unique<MovableEntity>(
        item->getTexturePath(),
        item->getTextureTopPos(),
        item->getTextureLeftPos(),
        item->getTextureWidth(),
        item->getTextureHeight(),
        itemScale
    );

    constexpr b2Vec2 localPlayerRightHand { -1.f, 0.9f };
    const b2Transform playerTransform { b2Body_GetTransform(m_bodyId) };
    const b2Vec2 worldHandPosition { b2TransformPoint(playerTransform, localPlayerRightHand) };

    m_equipedItem->Spawn(worldId, worldHandPosition);

    const float playerAngle { b2Rot_GetAngle(playerTransform.q) };

    float flippedAngle;
    if (item->name.find("bow") != std::string::npos)
    {
        flippedAngle = playerAngle - PI/2;
    }else
    {
        flippedAngle = playerAngle + PI;
    }

    const b2Rot flippedRot { std::cos(flippedAngle), std::sin(flippedAngle) };
    b2Body_SetTransform(m_equipedItem->m_bodyId, worldHandPosition, flippedRot);

    b2WeldJointDef weldDef = b2DefaultWeldJointDef();
    weldDef.bodyIdA = m_bodyId;
    weldDef.bodyIdB = m_equipedItem->m_bodyId;
    weldDef.collideConnected = false;

    weldDef.localAnchorA = localPlayerRightHand;
    weldDef.localAnchorB = b2Body_GetLocalPoint(m_equipedItem->m_bodyId, worldHandPosition);

    weldDef.referenceAngle = flippedAngle - playerAngle;

    m_itemJoint = b2CreateWeldJoint(worldId, &weldDef);
}


void Player::render(sf::RenderWindow& window) {
    m_frameCounter++;

    MovableEntity::render(window);
    if (m_equipedItem)
    {
        this->m_equipedItem->render(window);
    }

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


void Player::equipWeapon(const b2WorldId worldId)
{
    // Create and spawn the weapon
    m_weapon = std::make_unique<Weapon>(10, "../../assets/sword.png");

    // Get enemy position and spawn weapon nearby
    b2Vec2 enemyPos = getPosition();
    b2Vec2 worldAnchor { enemyPos.x + 0.3f, enemyPos.y + 0.9f };
    m_weapon->Spawn(worldId, worldAnchor);

    // Create joint configuration
    b2RevoluteJointDef jointDef = b2DefaultRevoluteJointDef();
    jointDef.bodyIdA = m_bodyId;
    jointDef.bodyIdB = m_weapon->m_bodyId;
    jointDef.collideConnected = false;


    // Set anchor points (right hand of enemy)
    jointDef.localAnchorA = b2Body_GetLocalPoint(m_bodyId, worldAnchor);

    worldAnchor = { m_weapon->getPosition().x, m_weapon->getPosition().y + 0.9f };
    jointDef.localAnchorB = b2Body_GetLocalPoint(m_weapon->m_bodyId, worldAnchor);

    // Configure joint limits and motor
    jointDef.enableLimit = true;
    jointDef.lowerAngle = -0.5 * PI;
    jointDef.upperAngle = 0.5 * PI;

    jointDef.referenceAngle = 180.f;

    jointDef.enableMotor = true;
    jointDef.motorSpeed = 0.0f;
    jointDef.maxMotorTorque = 20.0f;

    // Create joint
    m_weaponJoint = b2CreateRevoluteJoint(worldId, &jointDef);
}

void Player::doAttack(Entity::Player *player, const b2WorldId& worldId)
{
    equipWeapon(worldId);
    b2RevoluteJoint_EnableMotor(m_weaponJoint, true);
    if (b2RevoluteJoint_GetAngle(m_weaponJoint) <= -0.45 * PI)
        m_weapon->attack(20);
    else if (b2RevoluteJoint_GetAngle(m_weaponJoint) >= 0.45 * PI)
        m_weapon->attack(-20);
    if (m_weapon)
    {
        if (m_frameCounter % 60 == 0)
        {
            b2RevoluteJoint_EnableMotor(m_weaponJoint, true);
            if (b2RevoluteJoint_GetAngle(m_weaponJoint) <= -0.45 * PI)
                m_weapon->attack(20);
            else if (b2RevoluteJoint_GetAngle(m_weaponJoint) >= 0.45 * PI)
                m_weapon->attack(-20);
        }
    }
}
