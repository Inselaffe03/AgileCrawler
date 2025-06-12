#include "Hotbar.h"

#include <iostream>

#include "InventoryManager.h"


void Hotbar::setActiveSlotIndex(const int index)
{
    if (index < 0 || index >= slots.size())
    {
        std::cerr << "Invalid slot index: " << index << std::endl;
        return;
    }
    activeSlotIndex = index;
}

Slot Hotbar::getActiveSlot() const
{
    return slots[activeSlotIndex];
}


void Hotbar::handleAction() const
{
    std::cout << "Hotbar::handleAction()" << std::endl;
    std::cout << "Active Slot Index: " << activeSlotIndex << std::endl;
    if (slots[activeSlotIndex].hasItem)
    {
        std::cout << "Used Item: " << slots[activeSlotIndex].getItem()->name << std::endl;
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


