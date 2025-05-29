//
// Created by pat on 5/15/25.
//

#include "meleeEnemy.h"
using namespace Entity::Enemy;

void meleeEnemy::move(const b2Vec2& target)
{
    if (inReach(target))
    {
        setLinearVelocity(0.0f, 0.0f);
        return;
    }

    //b2Vec2 direction { getPosition().x - target.x, getPosition().y - target.y };
    b2Vec2 direction { target.x - getPosition().x, target.y - getPosition().y };
    float length = sqrt(direction.x * direction.x + direction.y * direction.y);

    if (length > 0)
    {
        direction.x /= length;
        direction.y /= length;
    }

    setLinearVelocity(direction.x * m_movementSpeed, direction.y * m_movementSpeed);
}

void meleeEnemy::doAttack(Player& player)
{
    //auto target { findPlayerPos( /*EINE INSTANZ vom player*/) };
    //moving towards the player
    //if inReach(target) swing sword
    move(player.getPosition());
    if (inReach(player.getPosition()))
    {
        if (m_weapon)
        {
            b2RevoluteJoint_EnableMotor(m_weaponJoint, true);
            b2RevoluteJoint_SetMotorSpeed(m_weaponJoint, 0.5f);
        }
    }
    else
    {
        b2RevoluteJoint_SetMotorSpeed(m_weaponJoint, 0.0f);
        b2RevoluteJoint_EnableMotor(m_weaponJoint, false);
    }
}

bool meleeEnemy::inReach(const b2Vec2& target) const
{
    const auto distance { b2Distance(this->getPosition(), target) };

    return distance <= m_attackRange;
}

void meleeEnemy::update() const
{
    MovableEntity::update();
    m_weapon->update();
}

void meleeEnemy::equipWeapon(const b2WorldId worldId)
{
    // Create and spawn the weapon
    m_weapon = std::make_unique<Weapon>(10);

    // Get enemy position and spawn weapon nearby
    b2Vec2 enemyPos = getPosition();
    m_weapon->Spawn(worldId, { enemyPos.x + 0.5f, enemyPos.y });

    // Create joint configuration
    b2RevoluteJointDef jointDef = b2DefaultRevoluteJointDef();
    jointDef.bodyIdA = m_bodyId;
    jointDef.bodyIdB = m_weapon->m_bodyId;
    jointDef.collideConnected = true;

    // Set anchor points (right hand of enemy)
    jointDef.localAnchorA = { 0.3f, 0.1f }; // Relative to enemy center
    jointDef.localAnchorB = { -0.2f, 0.0f }; // Relative to weapon center

    // Configure joint limits and motor
    jointDef.enableLimit = true;
    jointDef.lowerAngle = -0.25 * PI;
    jointDef.upperAngle = 0.25 * PI;

    jointDef.enableMotor = true;
    jointDef.motorSpeed = 0.0f;
    jointDef.maxMotorTorque = 1.0f;

    // Create joint
    m_weaponJoint = b2CreateRevoluteJoint(worldId, &jointDef);
}

void meleeEnemy::render(sf::RenderWindow& window)
{
    MovableEntity::render(window);
    if (m_weapon)
        this->m_weapon->render(window);
}

void meleeEnemy::Despawn()
{
    MovableEntity::Despawn();
    if (m_weapon)
        m_weapon->Despawn();
}
