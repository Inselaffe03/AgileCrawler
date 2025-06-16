#include "Inventory.h"

#include <iostream>

#include "InventoryManager.h"
#include "../Items/ItemFactory.h"

//std::vector<Item> Inventory::fillChest()
Inventory::Inventory(const int size, const int rowLength, const INVENTORY_TYPES type) : rowLength(rowLength),
    type(type), size(size)
{
    slots.reserve(size); // Reserve space for the slots
    for (int i = 0; i < size; ++i)
    {
        slots.emplace_back(*this); // Create Slots that have a reference to the Inventory
    }
    if (type != NOT_OPENED)
    {
        InventoryManager::addOrSetInventory(this, type); // Add the inventory to the currently open inventories
    }
}

Inventory::~Inventory()
{
    if (type != NOT_OPENED) // Not opened inventories are not part of the InventoryManager and don't need to be removed
    {
        InventoryManager::removeInventory(type);
    }
}

//Accessing a specific slot
Slot& Inventory::getSlot(const int index)
{
    return slots[index];
}

//Swap, Move or stack items in the inventory
void Inventory::moveSlot(const Inventory& fromInventory, const int fromIndex, const Inventory& toInventory,
                         const int toIndex)
{
    // Checking for errors
    if (fromIndex < 0 || fromIndex >= fromInventory.size || toIndex < 0 || toIndex >= toInventory.size)
    {
        std::cerr << "Invalid Item Index" << std::endl;
        return;
    }
    if (&fromInventory == &toInventory && fromIndex == toIndex)
    {
        return;
    }

    Slot& currentSlot = const_cast<Inventory&>(fromInventory).getSlot(fromIndex); //Get the current slot (Start)
    Slot& targetSlot = const_cast<Inventory&>(toInventory).getSlot(toIndex); //Target slot (End)
    if (targetSlot.hasItem)
    {
        if (targetSlot.getItem()->id == currentSlot.getItem()->id && targetSlot.getItem()->id != Items::None)
        { //Checking if both items are the same type and stack them if possible
            const int maxStack { currentSlot.getItem()->maxStackSize };
            const int totalAmount { targetSlot.getAmount() + currentSlot.getAmount() };
            if (totalAmount <= maxStack)
            { //Reset the old slot to empty
                targetSlot.setAmount(totalAmount);
                const std::shared_ptr<Item> emptyItem { ItemFactory::createItem(Items::None) };
                currentSlot.setItem(emptyItem);
                currentSlot.setAmount(0);
                return;
            }
            // If the stack limit is surpassed, split the items
            targetSlot.setAmount(maxStack);
            currentSlot.setAmount(totalAmount - maxStack);
            return;
        }

        // Swap items if they are different or one is empty
        currentSlot.swapWith(targetSlot);
    }
    else
    {
        // If the target slot is empty, move the item
        targetSlot.setItem(currentSlot.getItem());
        targetSlot.setAmount(currentSlot.getAmount());
        const std::shared_ptr<Item> emptyItem { ItemFactory::createItem(Items::None) };
        currentSlot.setItem(emptyItem);
        currentSlot.setAmount(0);
    }
}

//Manage dragging and dropping of items --> only one allowed at a time
bool Inventory::isAnySlotDragging() const
{
    for (int i = 0; i < size; ++i)
    {
        if (slots[i].isDragging)
        {
            return true;
        }
    }
    return false;
}


void Inventory::adjustInventoryPosition(const int windowHeight, const int windowWidth, float& xOffset, float& yOffset,
                                        int& leftPos, int& topPos) const
{
    xOffset = { 0 };
    yOffset = { 0 };
    leftPos = { 0 };
    topPos = { ((windowHeight) - (size / rowLength) * slotSize) / 2 };

    if (type == HOTBAR)
    {
        topPos = windowHeight - slotSize - 40;
    }
    if (InventoryManager::getAllInventories().size() == 3 && type != HOTBAR)
    {
        if (type == PLAYER_INVENTORY)
        {
            leftPos = (windowWidth - rowLength * slotSize) / 4;
        }
        else if (type == OTHER)
        {
            leftPos = ((windowWidth - rowLength * slotSize) / 4) * 3;
        }
    }
    else
    {
        leftPos = (windowWidth - rowLength * slotSize) / 2;
    }
}

//Drawing the slots
void Inventory::drawSlots(sf::RenderWindow& window, sf::Event& event, const int windowHeight, const int windowWidth)
{
    float xOffset;
    float yOffset;
    int leftPos;
    int topPos;
    adjustInventoryPosition(windowHeight, windowWidth, xOffset, yOffset, leftPos, topPos);

    sf::RectangleShape inventoryBorder;
    inventoryBorder.setSize(sf::Vector2f(rowLength * slotSize + 30, size / rowLength * slotSize + 30));
    inventoryBorder.setPosition(leftPos - 15, topPos - 15);
    inventoryBorder.setFillColor(sf::Color::White);
    inventoryBorder.setOutlineThickness(2.f);
    inventoryBorder.setOutlineColor(sf::Color::White);

    window.draw(inventoryBorder);

    for (int i { 0 }; i < size; i++)
    {
        slots[i].drawSlot(leftPos + xOffset, topPos + yOffset, slotSize, window);
        xOffset += slotSize;
        if ((i + 1) % rowLength == 0)
        {
            yOffset += slotSize;
            xOffset = 0;
        }
    }
}

void Inventory::drawItems(sf::RenderWindow& window, const sf::Event& event, const int windowHeight,
                          const int windowWidth)
{
    float xOffset;
    float yOffset;
    int leftPos;
    int topPos;
    adjustInventoryPosition(windowHeight, windowWidth, xOffset, yOffset, leftPos, topPos);

    for (int i { 0 }; i < size; i++)
    {
        slots[i].drawItem(leftPos + xOffset, topPos + yOffset, slotSize, window, event);
        xOffset += slotSize;
        if ((i + 1) % rowLength == 0)
        {
            yOffset += slotSize;
            xOffset = 0;
        }
    }
}


//Get the index of a slot in the inventory by reference
int Inventory::getSlotIndex(const Slot& slot) const
{
    for (int i = 0; i < size; ++i)
    {
        if (&slots[i] == &slot)
        {
            return i;
        }
    }
    return -1; // Slot not found
}

Slot *Inventory::getEmptySlot()
{
    for (auto& slot: slots)
    {
        if (!slot.hasItem)
        {
            return &slot;
        }
    }
    return nullptr;
}

Slot *Inventory::getSlotWithItem(const Items items)
{
    for (auto &slot : slots) {
        if (slot.hasItem && slot.getItem()->id == items && slot.getAmount() < slot.getItem()->maxStackSize) {
            return &slot;
        }
    }
    return nullptr;
}
