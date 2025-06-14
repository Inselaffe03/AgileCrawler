//
// Created by pat on 5/27/25.
//

#include "EquipedItem.h"

#include <utility>

#include "../../../Items/Item.h"

using namespace Entity;

EquipedItem::EquipedItem(std::shared_ptr<Item> item, const float scale)
    : MovableEntity(item->getTexturePath(), item->getTextureTopPos(), item->getTextureLeftPos(), item->getTextureWidth(), item->getTextureHeight(), scale), m_Item(std::move(item))
{
}

void EquipedItem::useItem()
{

}

void EquipedItem::update(b2Rot playerBodyRotation, b2Vec2 playerPosition)
{

    float playerAngle = b2Rot_GetAngle(playerBodyRotation);
    // Example: Sword points opposite to player's facing direction + its own default orientation
    b2Rot desiredWeaponRotation = b2MakeRot(playerAngle + PI);
    // If you need to implement rotational limits (like the old joint had),
    // you would adjust desiredWeaponRotation here based on playerAngle, a reference angle, and limits.

    b2Transform playerTransform = { playerPosition, playerBodyRotation };
    b2Vec2 playerAnchorWorld = b2TransformPoint(playerTransform, m_jointToOwner.localAnchorA);

    b2Vec2 weaponAnchorOffsetWorld = b2RotateVector(desiredWeaponRotation, m_jointToOwner.localAnchorB);
    b2Vec2 desiredWeaponPosition = b2Sub(playerAnchorWorld, weaponAnchorOffsetWorld);

    b2Body_SetTransform(this->m_bodyId, desiredWeaponPosition, desiredWeaponRotation);
}
