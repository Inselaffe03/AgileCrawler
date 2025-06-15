#ifndef RANGEDWEAPONS_H
#define RANGEDWEAPONS_H

#include "Weapons.h"

class RangedWeapons final : public Weapons
{
public:
    RangedWeapons() = delete;

    RangedWeapons(Items _id, std::string name, int maxStackSize,sf::IntRect normal, sf::IntRect charged, int price, int damage, float _velocity);

    std::string getAdditionalDisplayInfo() override;
    void doAttack() override;
    const float velocity { 0.f }; // Velocity of the projectile

    void update(float deltaTime);
    void startChargingAttack();
private:
    // shootArrow now takes a chargeRatio to determine power
    void shootArrow(float chargeRatio) const;


    bool isCurrentlyCharging() const;

    ///
    /// @return true if the player shoot an arrow again
    bool canAttack();


    bool m_isCharging;
    float m_chargeTime; // Seconds

    sf::IntRect m_chargedBowRect;  // Texture rect for charged bow
    sf::IntRect m_normalBowRect;   // Texture rect for normal bow

    static const float MAX_CHARGE_TIME;
    static const float MIN_ARROW_VELOCITY_MULTIPLIER;
    static const float MAX_ARROW_VELOCITY_MULTIPLIER;
};


#endif
