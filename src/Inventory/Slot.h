#ifndef SLOT_H
#define SLOT_H
#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/Graphics/RenderWindow.hpp"

class exampleItem {//Just for testing, remove when real items are implemented
public:
    int id{0}; //ID of the item
    int maxStackSize{64}; //Max stack size of the item
};



class Slot {
public:
    void setItem(const exampleItem &item); //Set the item in the slot
    void setAmount(int amount); //Set the amount of the item in the slot
    exampleItem getItem() const; //Get the item in the slot
    int getAmount() const; //Get the amount of the item in the slot
    void drawSlot(float x, float y, float SlotSize, sf::RenderWindow &window); //Drawing the slot
private:
    sf::RectangleShape inventorySlot; //Slot to be drawn
    exampleItem item; //Item currently in the slot
    int amount {0}; //Amount of the item if stackable. 0 = Slot is empty.
};

#endif
