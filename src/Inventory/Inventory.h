// Inventory.h
#ifndef INVENTORY_H
#define INVENTORY_H
#include <vector>
#include "Slot.h"

class Inventory {
public:
    Inventory() = delete;
    Inventory(int size, int rowLength);
    void drawSlots(sf::RenderWindow &window, sf::Event &event);
    Slot& getSlot(int index);
    void moveSlot(int fromIndex, int toIndex);
protected:
    int size;
    int rowLength;
    std::vector<Slot> slots;
};

#endif