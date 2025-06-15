#include "Hotbar.h"

#include <iostream>

#include "InventoryManager.h"
#include "../entityHandler.h"
#include "../entities/movableEntities/Player/Player.h"
#include "../Items/Weapons.h"
#include "../Items/RangedWeapons.h"
#include "../Items/ItemFactory.h"
#include "../Items/Potions.h"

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

    return item;
}

void Hotbar::handleActionPress() const
{
    const auto item {handleAction()};
    if (item == nullptr)
        return;

    const auto hotbar {dynamic_cast<Hotbar*>(InventoryManager::getSpecificInventory(INVENTORY_TYPES::HOTBAR))};

    if (item->type == ITEM_TYPE::POTION) //Remove one potion when it's used
    {
        const auto potion {std::dynamic_pointer_cast<Potions>(item)};
        if (!potion->applyPotionEffect())
        {
            std::cout << "Potion effect already applied. Potion won't be used" << std::endl;
            return; // If the potion effect was not applied, do not remove the potion
        }

        hotbar->getSlot(activeSlotIndex).setAmount(hotbar->getSlot(activeSlotIndex).getAmount() - 1);
        if (hotbar->getSlot(activeSlotIndex).getAmount() <= 0)
        {
            // If the slot is empty, set it to None
            hotbar->getSlot(activeSlotIndex).setItem(ItemFactory::createItem(Items::None));
            hotbar->getSlot(activeSlotIndex).setAmount(0);
            hotbar->setActiveSlotIndex(activeSlotIndex, m_WorldId, entityHandler::getInstance().getPlayer());
        }
    }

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


