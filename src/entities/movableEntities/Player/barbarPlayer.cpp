//
// Created by patrik on 6/13/25.
//

#include "barbarPlayer.h"
using namespace Entity;

void barbarPlayer::update()
{
    if (m_weapon)
    {
        m_weapon->update(this->getRotation(), this->getPosition());
    }
    Player::update();
}

void barbarPlayer::render(sf::RenderWindow& window)
{
    if (m_weapon)
    {
        m_weapon->render(window);
    }
    Player::render(window);
}

void barbarPlayer::equipWeapon(const b2WorldId worldId)
{
    if (!m_weapon)
        m_weapon = std::make_unique<Weapon>(10, "../../assets/sword.png");

    b2Transform playerTransform = b2Body_GetTransform(m_bodyId);

    const b2Vec2 localPlayerRightHand = { -1.f, 0.3f }; // players right hand
    b2Vec2 worldHandPosition = b2TransformPoint(playerTransform, localPlayerRightHand);

    m_weapon->Spawn(worldId, worldHandPosition);

    if (m_weapon) {
        b2Vec2 weaponLocalAnchor = {0.0f, 0.9f}; // swords pommel (schwertknauf)
        m_weapon->m_jointToOwner.localAnchorA = localPlayerRightHand; // Player's local anchor
        m_weapon->m_jointToOwner.localAnchorB = weaponLocalAnchor; // Weapon's local anchor1
    }
}

void barbarPlayer::doAttack(const b2WorldId& worldId)
{
    if (!m_weapon)
    {
        equipWeapon(worldId);
        m_dequipWeapon = false;
    }
    else
    {
        m_dequipWeapon = true;
    }
}

void barbarPlayer::dequipWeapon()
{
    if (m_weapon)
    {
        m_weapon->Despawn();
        m_weapon.reset();
    }
}

void barbarPlayer::sleepWeapon() const
{
    if (m_weapon && !b2Body_IsSleepEnabled(m_weapon->m_bodyId))
    {
        b2Body_EnableSleep(m_weapon->m_bodyId, true);
    }
}
