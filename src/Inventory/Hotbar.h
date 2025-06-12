#ifndef HOTBAR_H
#define HOTBAR_H
#include "Inventory.h"

class Hotbar : public Inventory
{
public:
    using Inventory::Inventory;

    Slot getActiveSlot() const; // Returns the active slot in the hotbar
    void setActiveSlotIndex(int index); // Sets the active slot index in the hotbar
    void handleAction() const;

private:
    int activeSlotIndex { 0 }; // Index of the currently active slot in the hotbar
};

#endif
