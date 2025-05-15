#include "Slot.h"
#include <iostream>


void Slot::setItem(const exampleItem &item) { //Set the item in the slot
    this->item = item;
}

void Slot::setAmount(const int amount) { //Set the amount of the item in the slot
    this->amount = amount;
    //Check amount cap here
}

exampleItem Slot::getItem() const //Get the item in the slot
{
    return item;
}

int Slot::getAmount() const {//Get the amount of the item in the slot
    return amount;
}