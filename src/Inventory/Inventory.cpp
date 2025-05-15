#include "Inventory.h"
#include <iostream>


//Constructor for Inventory. Initializes the size and rowLength of the inventory.
Inventory::Inventory(const int size, const int rowLength): size(size), rowLength(rowLength), slots(size)
{
}

//Accessing a specific slot
Slot& Inventory::getSlot(const int index)
{
    return slots[index];
}

//Move Slot function...

//Swap Slots function...


//Open with B.
//Create a displayable Menu
//Move items with drag & Drop
//1 Slot = ein Item
//2x5 Row
//Stackable Items

void Inventory::drawSlots(sf::RenderWindow& window)
{
    float xOffset { 0 }; //Offset for next slot
    float yOffset { 0 }; //Offset for next row
    float xStart { 50 }; //Start coordinate for x-axis
    float yStart { 50 }; //Start coordinate for y-axis

    for (int i { 0 }; i < size; i++)
    {
        slots[i].drawSlot(yStart + xOffset, yStart + yOffset, 30, window);
        xOffset += 31;
        if ((i + 1) % rowLength == 0)
        {
            yOffset += 31;
            xOffset = 0;
        }
    }
}
