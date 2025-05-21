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
void Inventory::moveSlot(const int fromIndex, const int toIndex)
{
    if (fromIndex < 0 || fromIndex >= size || toIndex < 0 || toIndex >= size)
    {
        std::cerr << "Invalid Item Index" << std::endl;
        return;
    }
    if (fromIndex == toIndex)
    {
        return;
    }
    Slot& currentSlot { this->getSlot(fromIndex) }; //Get the current slot (Start)
    Slot& targetSlot { this->getSlot(toIndex) }; //Target slot (End)
    if (targetSlot.getItem().id == currentSlot.getItem().id)
    { //Checking if both items are the same type and stack them if possible
        if (currentSlot.getItem().maxStackSize >= targetSlot.getAmount() + currentSlot.getAmount())
        {
            const int newAmount = targetSlot.getAmount() + currentSlot.getAmount();
            targetSlot.setAmount(newAmount);
            currentSlot.setAmount(0); //Set the current slot to empty
            currentSlot.setItem(exampleItem {}); //Set the current slot to empty
            return;
        }
        //If max. Stack-Limit is exceeded
        const int remainingAmount = (targetSlot.getAmount() + currentSlot.getAmount()) - currentSlot.getItem().
                                    maxStackSize;
        targetSlot.setAmount(currentSlot.getItem().maxStackSize);
        currentSlot.setAmount(remainingAmount);
        return;
    }
    auto const tempSlot = targetSlot;
    targetSlot.setItem(currentSlot.getItem());
    targetSlot.setAmount(currentSlot.getAmount());
    currentSlot.setItem(tempSlot.getItem());
    currentSlot.setAmount(tempSlot.getAmount());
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
void Inventory::drawSlots(sf::RenderWindow& window, sf::Event& event)
{
    float slotSize = 30;
    float xOffset { 0 }; //Offset for next slot
    float yOffset { 0 }; //Offset for next row
    float xStart { 250 }; //Start coordinate for x-axis
    float yStart { 200 }; //Start coordinate for y-axis

    sf::RectangleShape inventoryBorder;
    inventoryBorder.setSize(sf::Vector2f(rowLength * slotSize + 20, size / rowLength * slotSize + 20));
    inventoryBorder.setPosition(xStart - 10, yStart - 10);
    inventoryBorder.setFillColor(sf::Color::White);
    inventoryBorder.setOutlineThickness(2.f);
    inventoryBorder.setOutlineColor(sf::Color::White);

    window.draw(inventoryBorder);

    for (int i { 0 }; i < size; i++)
    {
        slots[i].drawSlot(xStart + xOffset, yStart + yOffset, 30, window);
        xOffset += 30;
        if ((i + 1) % rowLength == 0)
        {
            yOffset += 30;
            xOffset = 0;
        }
    }
    xOffset = 0;
    yOffset = 0;
    for (int i { 0 }; i < size; i++)
    {
        slots[i].drawItem(xStart + xOffset, yStart + yOffset, 30, window, event);
        xOffset += 31;
        if ((i + 1) % rowLength == 0)
        {
            yOffset += 31;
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
