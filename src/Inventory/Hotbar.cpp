#include "Hotbar.h"

#include <iostream>

#include "InventoryManager.h"
#include "../entityHandler.h"
#include "../entities/movableEntities/Player/Player.h"
#include "../Items/ItemFactory.h"


#include "../Items/Weapons.h"
#include "../Items/RangedWeapons.h"

namespace Entity
{
    class Player;
}

Hotbar::Hotbar(const int size, const int rowLength, const INVENTORY_TYPES type, const b2WorldId m_WorldId) : Inventory(size, rowLength, type), m_WorldId(m_WorldId)
{
}

void Hotbar::setActiveSlotIndex(const int index, const b2WorldId worldId, Entity::Player * player)
{
    if (index < 0 || index >= slots.size())
    {
        std::cerr << "Invalid slot index: " << index << std::endl;
        return;
    }
    activeSlotIndex = index;

    const auto item {slots[activeSlotIndex].getItem()};
    player->equipItem(worldId, item);
}

Slot Hotbar::getActiveSlot() const
{
    return slots[activeSlotIndex];
}

int Hotbar::getActiveSlotIndex() const
{
    return activeSlotIndex;
}


std::shared_ptr<Item> Hotbar::handleAction() const
{
    auto item { slots[activeSlotIndex].getItem() };
    if (item == nullptr)
        return nullptr;

   /* std::cout << "Hotbar::handleAction()" << std::endl;
    std::cout << "Active Slot Index: " << activeSlotIndex << std::endl;
    std::cout << "Used Item: " << item->name << std::endl;
*/
    return item;
}

void Hotbar::handleActionPress() const
{
     const auto item {handleAction()};
    if (auto *rangedWeapon = dynamic_cast<RangedWeapons*>(item.get()))
    {
        rangedWeapon->startChargingAttack();
    }
}

void Hotbar::handleActionRelease() const
{
    const auto item {handleAction()};
    if (Weapons *weapon = dynamic_cast<Weapons *>(item.get()))
    {
        weapon->doAttack();
    }
}

void Hotbar::handleActionHold(float deltaTime) const
{
    const auto item {handleAction()};
    if (auto *rangedWeapon = dynamic_cast<RangedWeapons*>(item.get()))
    {
        rangedWeapon->update(deltaTime);
    }
}

void Hotbar::drawActiveSlot(sf::RenderWindow& window, const int windowHeight, const int windowWidth)
{
    constexpr int SlotSize = 50;
    const int x {((windowWidth - rowLength * slotSize) / 2) + slotSize*activeSlotIndex}; // Center the hotbar in the window
    const int y {windowHeight - SlotSize - 40}; // Position the hotbar at the bottom of the window
    const sf::Color slotColor(60, 60, 60);
    activeSlot.setSize(sf::Vector2f(SlotSize, SlotSize));
    activeSlot.setPosition(x, y);
    activeSlot.setFillColor(slotColor);
    activeSlot.setOutlineThickness(2.f);
    activeSlot.setOutlineColor(sf::Color::White);
    window.draw(activeSlot);
}


