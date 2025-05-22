#include "Inventory.h"
#include <iostream>
#include "Slot.h"


Inventory::Inventory(const int size, const int rowLength) : size(size), rowLength(rowLength)
{
    slots.reserve(size); // Reserve space for the slots
    for (int i = 0; i < size; ++i)
    {
        slots.emplace_back(*this); // Create Slots that have a reference to the Inventory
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

    if (targetSlot.getItem().id == currentSlot.getItem().id && targetSlot.getItem().id != 0)
    { //Checking if both items are the same type and stack them if possible
        const int maxStack = currentSlot.getItem().maxStackSize;
        const int totalAmount = targetSlot.getAmount() + currentSlot.getAmount();
        if (totalAmount <= maxStack)
        {
            targetSlot.setAmount(totalAmount);
            currentSlot.setAmount(0);
            currentSlot.setItem(exampleItem {});
            return;
        }
        // If the stack limit is surpassed
        targetSlot.setAmount(maxStack);
        currentSlot.setAmount(totalAmount - maxStack);
        return;
    }

    // Swap items if they are different or one is empty
    const exampleItem tempItem = targetSlot.getItem();
    const int tempAmount = targetSlot.getAmount();

    targetSlot.setItem(currentSlot.getItem());
    targetSlot.setAmount(currentSlot.getAmount());

    currentSlot.setItem(tempItem);
    currentSlot.setAmount(tempAmount);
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

//Drawing the slots (inventory + items)
void Inventory::drawSlots(sf::RenderWindow& window, sf::Event& event, int windowHeight, int windowWidth)
{
    const int slotSize { (windowWidth / 4) / rowLength };
    float xOffset { 0 }; //Offset for next slot
    float yOffset { 0 }; //Offset for next row
    const int xStart { ((windowWidth) - (rowLength) * slotSize) / 2 }; //Start coordinate for x-axis
    const int yStart { ((windowHeight) - (size / rowLength) * slotSize) / 2 }; //Start coordinate for y-axis

    sf::RectangleShape inventoryBorder;
    inventoryBorder.setSize(sf::Vector2f(rowLength * slotSize + 30, size / rowLength * slotSize + 30));
    inventoryBorder.setPosition(static_cast<float>(xStart) - 10, yStart - 10);
    inventoryBorder.setFillColor(sf::Color::White);
    inventoryBorder.setOutlineThickness(2.f);
    inventoryBorder.setOutlineColor(sf::Color::White);

    window.draw(inventoryBorder);

    for (int i { 0 }; i < size; i++)
    {
        slots[i].drawSlot(xStart + xOffset, yStart + yOffset, slotSize, window);
        xOffset += slotSize;
        if ((i + 1) % rowLength == 0)
        {
            yOffset += slotSize;
            xOffset = 0;
        }
    }
    xOffset = 0;
    yOffset = 0;
    for (int i { 0 }; i < size; i++)
    {
        slots[i].drawItem(xStart + xOffset, yStart + yOffset, slotSize, window, event);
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
