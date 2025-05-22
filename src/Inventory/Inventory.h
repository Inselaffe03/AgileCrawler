// Inventory.h
#ifndef INVENTORY_H
#define INVENTORY_H
#include <vector>
#include "Slot.h"

class Inventory
{
public:
    Inventory() = delete;

    Inventory(int size, int rowLength);

    void drawSlots(sf::RenderWindow& window, sf::Event& event, int windowHeight, int windowWidth);

    int getSlotIndex(const Slot& slot) const;

    Slot& getSlot(int index);

    //Static to allow different inventories to move items between each other
    static void moveSlot(const Inventory& fromInventory, int fromIndex, const Inventory& toInventory, int toIndex);

    bool isAnySlotDragging() const;

    const int size;

protected:
    int rowLength;
    std::vector<Slot> slots;
};

#endif
