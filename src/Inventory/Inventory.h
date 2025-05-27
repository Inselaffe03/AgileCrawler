// Inventory.h
#ifndef INVENTORY_H
#define INVENTORY_H
#include <vector>
#include <iostream>
#include "../Inventory/Slot.h"

class Slot; // TODO Wieso muss man das hier angeben obwohls importiert ist?

enum INVENTORY_TYPES {
    HOTBAR,
    PLAYER_INVENTORY,
    OTHER,
};

class Inventory
{
protected:
    int rowLength;
    INVENTORY_TYPES type; // Type of the inventory. Used for positioning
    std::vector<Slot> slots;

public:
    const int size;

    Inventory() = delete;

    Inventory(int size, int rowLength, INVENTORY_TYPES type);

    ~Inventory();

    void drawSlots(sf::RenderWindow& window, sf::Event& event, int leftPos, int topPos);

    int getSlotIndex(const Slot& slot) const;

    Slot& getSlot(int index);

    //Static to allow different inventories to move items between each other
    static void moveSlot(const Inventory& fromInventory, int fromIndex, const Inventory& toInventory, int toIndex);

    bool isAnySlotDragging() const;
};

#endif
