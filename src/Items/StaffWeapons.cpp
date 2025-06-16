#include "StaffWeapons.h"
#include <iomanip>
#include <sstream>
#include "Item.h"
#include "../entityHandler.h"

StaffWeapons::StaffWeapons(const Items _id, std::string name, const int maxStackSize, const int textureTopPos,
                           const int textureLeftPos, const int textureWidth, const int textureHeight, const int price,
                           const int damage, const float _velocity, std::vector<Effects> m_effects) : Weapons(_id, std::move(name), maxStackSize,
                                                                              textureTopPos, textureLeftPos,
                                                                              textureWidth,
                                                                              textureHeight, price, damage,
                                                                              STAFFWEAPON),
                                                                      velocity(_velocity)
{
    this->m_effects.insert(this->m_effects.end(), m_effects.begin(), m_effects.end());

    if (this->name.find("Green") != std::string::npos)
    {
        m_projectileTexturePath = "../../assets/Poison_Projectile.png";
    }
    else
    {
        m_projectileTexturePath = "../../assets/LifeSteal_Projectile.png";
    }
}

std::string StaffWeapons::getAdditionalDisplayInfo()
{
    std::stringstream ss;
    ss << "Damage: " << getDamage() << "\n" << "Range: "
            << std::fixed << std::setprecision(1) <<
            velocity; // Display damage and projectile velocity with only one decimal space
    return ss.str();
}

void StaffWeapons::doAttack()
{
    auto player = entityHandler::getInstance().getPlayer();

    if (player->getMana() < 10)
    {
        std::cout << "not enough mana to use the Staff" << std::endl;
        return;
    }
    player->setMana(player->getMana() - 10);

    const float playerAngle { b2Rot_GetAngle(entityHandler::getInstance().getPlayer()->getRotation()) + PI * 0.5f };
    const auto playerPos { entityHandler::getInstance().getPlayer()->getPosition() };

    const b2Vec2 velocityVec {
    25.f * cosf(playerAngle),
    25.f * sinf(playerAngle)
    };

    entityHandler::getInstance().createMagicProjectile(playerPos, b2MakeRot(playerAngle - PI * 0.5f), velocityVec, this,
                                                       m_effects);
}
