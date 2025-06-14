#include "Hotbar.h"

#include <iostream>

#include "InventoryManager.h"
#include "../entities/movableEntities/Player/Player.h"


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


void Hotbar::handleAction() const
{
    const auto item {slots[activeSlotIndex].getItem()};
    if (item == nullptr)
        return;

    std::cout << "Hotbar::handleAction()" << std::endl;
    std::cout << "Active Slot Index: " << activeSlotIndex << std::endl;
    std::cout << "Used Item: " << item->name << std::endl;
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


