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

void Inventory::drawSlots(sf::RenderWindow &window)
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
}
