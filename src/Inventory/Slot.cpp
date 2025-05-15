#include "Slot.h"
#include <iostream>
#include "SFML\Graphics.hpp"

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

void Slot::drawSlot(float x, float y, float SlotSize, sf::RenderWindow &window) {
  sf::Color slotColor(190, 190, 190);
  inventorySlot.setSize(sf::Vector2f(SlotSize, SlotSize));
  inventorySlot.setPosition(x, y);
  inventorySlot.setFillColor(slotColor);
  inventorySlot.setOutlineThickness(2.f);
  inventorySlot.setOutlineColor(sf::Color::White);

  window.draw(inventorySlot);
}