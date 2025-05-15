// Inventory.h
#ifndef INVENTORY_H
#define INVENTORY_H
#include <vector>
#include "Slot.h"

class Inventory {
public:
    Inventory() = delete;
    Inventory(int size, int rowLength);
    Slot& getSlot(int index);
private:
    int size;
    int rowLength;
    std::vector<Slot> slots;
};

#endif