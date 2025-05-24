#ifndef SLOT_H
#define SLOT_H
#include "SFML/Graphics.hpp"
#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/Text.hpp"
#include "../Inventory/Inventory.h"
#include "../Items/Item.h"

class Inventory; //Forward declaration to make the compiler happy


class Slot
{
public:
    explicit Slot(Inventory& inventoryRef) : inventory(inventoryRef)
    {
    }

    void setItem(const Item& item); //Set the item in the slot
    void setAmount(int amount); //Set the amount of the item in the slot
    Item getItem() const; //Get the item in the slot
    int getAmount() const; //Get the amount of the item in the slot
    void drawSlot(float x, float y, float SlotSize, sf::RenderWindow& window); //Drawing the slot
    void drawItem(float x, float y, float SlotSize, sf::RenderWindow& window, const sf::Event& event);

    bool hasItem = false;
    bool isDragging = false; //Is the item currently being dragged
private:
    sf::CircleShape itemShape;
    sf::Vector2i dragOffset;
    Inventory& inventory;
    sf::RectangleShape inventorySlot; //Slot to be drawn
    Item item; //Item currently in the slot
    int amount { 0 }; //Amount of the item if stackable. 0 = Slot is empty.
    sf::Font font; //Font for the label
    sf::Text label; //Used to display item information on hoover
};

#endif
