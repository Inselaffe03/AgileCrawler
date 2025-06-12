#include "Hotbar.h"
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
    std::cout << "Used Item: " << slots[activeSlotIndex].getItem()->name << std::endl;
}


