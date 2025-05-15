#include "Inventory.h"
#include <iostream>


//Constructor for Inventory. Initializes the size and rowLength of the inventory.
Inventory::Inventory(const int size, const int rowLength): size(size), rowLength(rowLength), slots(size) {}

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



