#ifndef INVENTORY_H
#define INVENTORY_H
#include <iostream>
#include <vector>
#include <SFML/Graphics/RenderWindow.hpp>
#include "../Inventory/Slot.h"
#include "../Items/Item.h"
#include <random>
#include <iostream>

class Slot; // TODO Wieso muss man das hier angeben obwohls importiert ist?

enum INVENTORY_TYPES
{
    HOTBAR,
    PLAYER_INVENTORY,
    OTHER,
    NOT_OPENED, //Used if chests already have a set inventory but are not yet opened
};

class Inventory
{
    friend class InventoryManager; //Allows InventoryManager to change the Inventory type

protected:
    int rowLength;
    std::vector<Slot> slots;
    int slotSize { 50 };

    void adjustInventoryPosition(int windowHeight, int windowWidth, float& xOffset, float& yOffset, int& leftPos,
                                 int& topPos) const;

public:

    const int size;
    INVENTORY_TYPES type; // Type of the inventory. Used for positioning

    Inventory() = delete;

    Inventory(int size, int rowLength, INVENTORY_TYPES type);

    ~Inventory();

    virtual void drawSlots(sf::RenderWindow& window, sf::Event& event, int windowHeight, int windowWidth);

    void drawItems(sf::RenderWindow& window, const sf::Event& event, int windowHeight, int windowWidth);

    int getSlotIndex(const Slot& slot) const;

    Slot& getSlot(int index);

    Slot* getEmptySlot();

    Slot* getSlotWithItem(Items items);

    //Static to allow different inventories to move items between each other
    static void moveSlot(const Inventory& fromInventory, int fromIndex, const Inventory& toInventory, int toIndex);

    bool isAnySlotDragging() const;
};

#endif
