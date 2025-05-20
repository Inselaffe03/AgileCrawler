#include "Slot.h"

#include <iostream>

#include "Inventory.h"
#include "SFML\Graphics.hpp"

void Slot::setItem(const exampleItem& item)
{ //Set the item in the slot
    this->item = item;
    if (item.id != 0) //Check if the item is empty
    {
        hasItem = true; // Markiere den Slot als belegt
    }
    else
    {
        hasItem = false; // Markiere den Slot als frei
    }
}

void Slot::setAmount(const int amount)
{ //Set the amount of the item in the slot
    this->amount = amount;
    //Check amount cap here
}

exampleItem Slot::getItem() const
{ //Get the item in the slot
    return item;
}

int Slot::getAmount() const
{ //Get the amount of the item in the slot
    return amount;
}

void Slot::drawSlot(float x, float y, float SlotSize, sf::RenderWindow& window)
{
    sf::Color slotColor(190, 190, 190);
    inventorySlot.setSize(sf::Vector2f(SlotSize, SlotSize));
    inventorySlot.setPosition(x, y);
    inventorySlot.setFillColor(slotColor);
    inventorySlot.setOutlineThickness(2.f);
    inventorySlot.setOutlineColor(sf::Color::White);


    window.draw(inventorySlot);
}



void Slot::drawItem(float x, float y, float SlotSize, sf::RenderWindow& window, sf::Event& event)
{
    if (hasItem)
    {
        itemShape.setRadius(SlotSize / 3);
        itemShape.setFillColor(sf::Color::Red); // Beispielitem, replace with sprite later
        if (!isDragging)
        {
            itemShape.setPosition(x + SlotSize / 2 - itemShape.getRadius(), y + SlotSize / 2 - itemShape.getRadius());
        }
        window.draw(itemShape);

        // Drag-and-Drop-Logik
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        if (inventorySlot.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)))
        {
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
            {
                isDragging = true;
                dragOffset = {
                mousePos.x - static_cast<int>(itemShape.getPosition().x),
                mousePos.y - static_cast<int>(itemShape.getPosition().y)
                };
            }
        }

        if (isDragging)
        {
            itemShape.setPosition(static_cast<float>(mousePos.x - dragOffset.x),
                                  static_cast<float>(mousePos.y - dragOffset.y));
        }

        if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left)
        {
            isDragging = false;
            //inventory.moveSlot(1, 7);
            //std::cout << "Slot 3" << inventory.getSlot(3).amount << std::endl;
            // for (int i = 0; i < 10; ++i)
            // {
            //     if (inventory.getSlot(i).inventorySlot.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)))
            //     {
            //         // Swap items
            //         inventory.moveSlot(1, 7);
            //         break;
            //     }
            // }
        }
    }
}
