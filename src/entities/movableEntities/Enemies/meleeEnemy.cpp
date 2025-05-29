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
    ++m_frameCounter;
    //auto target { findPlayerPos( /*EINE INSTANZ vom player*/) };
    //moving towards the player
    //if inReach(target) swing sword
    move(player.getPosition());
    if (inReach(player.getPosition()))
    {
        if (m_weapon && m_frameCounter % 60 == 0)
        {
            std::cout << "current angle: " << b2RevoluteJoint_GetAngle(m_weaponJoint) << std::endl;
            b2RevoluteJoint_EnableMotor(m_weaponJoint, true);
            if (b2RevoluteJoint_GetAngle(m_weaponJoint) <= -0.45 * PI)
                b2RevoluteJoint_SetMotorSpeed(m_weaponJoint, 10.0f);
            else if (b2RevoluteJoint_GetAngle(m_weaponJoint) >= 0.45 * PI)
                b2RevoluteJoint_SetMotorSpeed(m_weaponJoint, -10.0f);
        }
    }
    else
    {
        // Return to neutral position when not attacking
        b2RevoluteJoint_SetMotorSpeed(m_weaponJoint, 0);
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
    m_weapon->Spawn(worldId, { enemyPos.x + 0.25f, enemyPos.y - 0.1f });

    // Create joint configuration
    b2RevoluteJointDef jointDef = b2DefaultRevoluteJointDef();
    jointDef.bodyIdA = m_bodyId;
    jointDef.bodyIdB = m_weapon->m_bodyId;
    jointDef.collideConnected = false;

    b2Vec2 worldAnchor { enemyPos.x + 0.3f, enemyPos.y - 0.9f };

    // Set anchor points (right hand of enemy)

    jointDef.localAnchorA = b2Body_GetLocalPoint(m_bodyId, worldAnchor);
    jointDef.localAnchorB = b2Body_GetLocalPoint(m_weapon->m_bodyId, worldAnchor);

    // Configure joint limits and motor
    jointDef.enableLimit = true;
    jointDef.lowerAngle = -0.5 * PI;
    jointDef.upperAngle = 0.5 * PI;

    jointDef.referenceAngle = 0.0f;

    jointDef.enableMotor = true;
    jointDef.motorSpeed = 0.0f;
    jointDef.maxMotorTorque = 10.0f;

    // Create joint
    m_weaponJoint = b2CreateRevoluteJoint(worldId, &jointDef);
}

void meleeEnemy::render(sf::RenderWindow& window)
{
    MovableEntity::render(window);
    if (m_weapon)
        this->m_weapon->render(window);
}
