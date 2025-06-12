#ifndef SLOT_H
#define SLOT_H
#include "../Inventory/Inventory.h"
#include "../Items/Item.h"
#include "SFML/Graphics.hpp"
#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/Text.hpp"

class Inventory; //Forward declaration to make the compiler happy


class Slot
{
public:
    explicit Slot(Inventory& inventoryRef) : inventory(inventoryRef), item()
    {
    }

    void setItem(const std::shared_ptr<Item>& _item); //Set the _item in the slot
    void setAmount(int _amount); //Set the _amount of the item in the slot
    std::shared_ptr<Item> getItem() const; //Get the item in the slot
    int getAmount() const; //Get the amount of the item in the slot
    void drawSlot(float x, float y, float SlotSize, sf::RenderWindow& window); //Drawing the slot
    void swapWith(Slot& other);

    void drawItem(float x, float y, float SlotSize, sf::RenderWindow& window, const sf::Event& event);

    bool hasItem { false };
    bool isDragging { false }; //If the item currently being dragged
private:
    sf::Vector2i dragOffset;
    Inventory& inventory;
    sf::RectangleShape inventorySlot; //Slot to be drawn
    std::shared_ptr<Item> item; //Item currently in the slot
    int amount { 0 }; //Amount of the item if stackable. 0 = Slot is empty.
    sf::Font font; //Font for the label
    sf::Text label; //Used to display item information on hover
};

#endif
