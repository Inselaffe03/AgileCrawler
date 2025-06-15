#include "RangedWeapons.h"
#include "Item.h"
#include <iomanip>
#include <sstream>

#include "../entityHandler.h"
#include "../InputHandler.h"
#include "../Settings/Settings.h"
#include "box2d/math_functions.h"

RangedWeapons::RangedWeapons(const Items _id, std::string name, const int maxStackSize, const sf::IntRect normal,
                             const sf::IntRect charged, const int price,
                             const int damage, const float _velocity) : Weapons(_id, std::move(name), maxStackSize,
                                                                            normal.top, normal.left, normal.width,
                                                                            normal.height, price, damage, RANGEDWEAPON),
                                                                        velocity(_velocity)
{
    m_normalBowRect = normal;
    m_chargedBowRect = charged;
    //m_normalBowRect = sf::IntRect(64, 312, 24, 52);
    //m_chargedBowRect = sf::IntRect(304, 304, 52, 52);
    m_isCharging = false;
    m_chargeTime = 0.0f;
}

const float RangedWeapons::MAX_CHARGE_TIME = 2.0f;
const float RangedWeapons::MIN_ARROW_VELOCITY_MULTIPLIER = 0.3f;
const float RangedWeapons::MAX_ARROW_VELOCITY_MULTIPLIER = 1.5f;

std::string RangedWeapons::getAdditionalDisplayInfo()
{
    std::stringstream ss;
    ss << "Damage: " << getDamage() << "\n" << "Range: "
            << std::fixed << std::setprecision(1) <<
            velocity; // Display damage and projectile velocity with only one decimal space
    return ss.str();
}

// Called when attack input is RELEASED
void RangedWeapons::doAttack()
{
    if (m_isCharging)
    {
        float chargeRatio = m_chargeTime / MAX_CHARGE_TIME;
        chargeRatio = std::min(chargeRatio, 1.0f);

        if (m_chargeTime > 0.0f && chargeRatio < 0.1f)
            chargeRatio = 0.1f;
        else if (m_chargeTime == 0.0f)
            chargeRatio = 0.0f;

        if (chargeRatio > 0.05f)
        {
            shootArrow(chargeRatio);
        }

        m_isCharging = false;
        m_chargeTime = 0.0f;
    }
}

// Call this method each frame in your game loop
void RangedWeapons::shootArrow(float chargeRatio) const
{
    float baseArrowVelocity = 25.0f;

    float finalVelocityMagnitude = baseArrowVelocity * (MIN_ARROW_VELOCITY_MULTIPLIER +
                                                        chargeRatio * (
                                                            MAX_ARROW_VELOCITY_MULTIPLIER -
                                                            MIN_ARROW_VELOCITY_MULTIPLIER));

    if (chargeRatio > 0 && finalVelocityMagnitude < baseArrowVelocity * MIN_ARROW_VELOCITY_MULTIPLIER)
    {
        finalVelocityMagnitude = baseArrowVelocity * MIN_ARROW_VELOCITY_MULTIPLIER;
    }
    else if (chargeRatio == 0.0f)
    {
        finalVelocityMagnitude = 0.0f;
    }

    if (finalVelocityMagnitude <= 0.01f)
        return;

    float playerAngle = b2Rot_GetAngle(entityHandler::getInstance().getPlayer()->getRotation()) + PI * 0.5f;

    b2Vec2 arrowVelocityVec = {
    finalVelocityMagnitude * cosf(playerAngle),
    finalVelocityMagnitude * sinf(playerAngle)
    };

    entityHandler::getInstance().createProjectile(arrowVelocityVec); // create arrow at the players pos
}

void RangedWeapons::startChargingAttack()
{
    if (!m_isCharging && canAttack()) // Assuming canAttack() checks cooldowns etc.
    {
        m_isCharging = true;
        m_chargeTime = 0.0f;
        if (m_sprite.getTexture()) // Ensure texture is loaded on m_sprite
        {
            /*m_sprite.setTextureRect(m_normalBowRect);
            m_sprite.setOrigin(m_normalBowRect.width / 2.f, m_normalBowRect.height / 2.f);
            m_sprite.setColor(sf::Color::White); // Make bow sprite visible
            */
        }
        else
        {
            std::cerr << "RangedWeapon::startChargingAttack: m_sprite has no texture!" << std::endl;
        }
    }
}

bool RangedWeapons::isCurrentlyCharging() const
{
    return m_isCharging;
}

bool RangedWeapons::canAttack()
{
    if ((m_frameCounter - entityHandler::getInstance().getPlayer()->getTraits()->find("Dexterity")->second) > 66)
    {
        m_frameCounter = 0;
        return true;
    }
    return false;
}

// Call this method each frame in your game loop for the archerPlayer instance
void RangedWeapons::update(float deltaTime)
{
    m_frameCounter++;
    if (m_isCharging)
    {
        m_chargeTime += deltaTime;

        if (m_chargeTime >= MAX_CHARGE_TIME)
        {
            // Switch to charged bow sprite if not already set
            if (m_sprite.getTextureRect() != m_chargedBowRect)
            {
                //m_sprite.setTextureRect(m_chargedBowRect);
                //m_sprite.setOrigin(m_chargedBowRect.width / 2.f,m_chargedBowRect.height / 2.f); // Adjust origin for charged bow
            }
        }
        else
        {
            // Ensure normal bow sprite is shown if charge is not max
            if (m_sprite.getTextureRect() != m_normalBowRect)
            {
                //m_sprite.setTextureRect(m_normalBowRect);
                //m_sprite.setOrigin(m_normalBowRect.width / 2.f,m_normalBowRect.height / 2.f); // Adjust origin for normal bow
            }
        }
    }
}
