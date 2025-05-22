#include "Slot.h"
#include "Inventory.h"
#include "SFML/Graphics.hpp"

void Slot::setItem(const exampleItem& item)
{ //Set the item in the slot
    this->item = item;
    if (item.id != 0) //Check if the item is empty
    {
        hasItem = true;
    }
    else
    {
        hasItem = false;
    }
}

void Slot::setAmount(const int amount)
{ //Set the amount of the item in the slot
    this->amount = amount;
    //Check the amount cap here
}

exampleItem Slot::getItem() const
{ //Get the item in the slot
    return item;
}

int Slot::getAmount() const
{ //Get the amount of the item in the slot
    return amount;
}

void Slot::drawSlot(const float x, const float y, const float SlotSize, sf::RenderWindow& window)
{
    const sf::Color slotColor(190, 190, 190);
    inventorySlot.setSize(sf::Vector2f(SlotSize, SlotSize));
    inventorySlot.setPosition(x, y);
    inventorySlot.setFillColor(slotColor);
    inventorySlot.setOutlineThickness(2.f);
    inventorySlot.setOutlineColor(sf::Color::White);


    window.draw(inventorySlot);
}


void Slot::drawItem(const float x, const float y, const float SlotSize, sf::RenderWindow& window,
                    const sf::Event& event)
{
    if (hasItem)
    {
        itemShape.setRadius(SlotSize / 3);
        if (item.id == 1)
        {
            itemShape.setFillColor(sf::Color::Red); // Beispielitem, replace with sprite later
        }
        else
        {
            itemShape.setFillColor(sf::Color::Blue); // Beispielitem, replace with sprite later
        }
        if (!isDragging)
        {
            itemShape.setPosition(x + SlotSize / 2 - itemShape.getRadius(), y + SlotSize / 2 - itemShape.getRadius());
        }
        window.draw(itemShape);

        // Drag-and-Drop-Logic
        const sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        if (inventorySlot.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)))
        {
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
            {
                if (!inventory.isAnySlotDragging())
                {
                    isDragging = true;
                    dragOffset = {
                    mousePos.x - static_cast<int>(itemShape.getPosition().x),
                    mousePos.y - static_cast<int>(itemShape.getPosition().y)
                    };
                }
            }
            else
            {
                // Hoover-Effect after one second of hoovering over the item
                static sf::Clock hoverClock;
                static const Slot *lastHoveredSlot { nullptr };

                if (lastHoveredSlot != this)
                {
                    hoverClock.restart();
                    lastHoveredSlot = this;
                }

                if (hoverClock.getElapsedTime().asSeconds() > 1.0f)
                {
                    //Drawing Item Info
                    constexpr int hoverHeight = 40;
                    sf::RectangleShape hoverRect(sf::Vector2f(100, hoverHeight));
                    hoverRect.setFillColor(sf::Color(220, 220, 220, 220));
                    hoverRect.setOutlineThickness(1.f);
                    hoverRect.setOutlineColor(sf::Color::Black);
                    hoverRect.setPosition(x, y - hoverHeight);
                    window.draw(hoverRect);

                    font.loadFromFile("../../assets/fonts/arial.ttf");
                    label.setFont(font);
                    label.setString("Name / ID: " + std::to_string(item.id) + "\nAmount: " + std::to_string(amount));
                    label.setCharacterSize(16);
                    label.setFillColor(sf::Color::Black);
                    label.setPosition(x, y - hoverHeight);

                    window.draw(label);
                }
            }
        }

        if (isDragging)
        {
            itemShape.setPosition(static_cast<float>(mousePos.x - dragOffset.x),
                                  static_cast<float>(mousePos.y - dragOffset.y));
        }

        if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left)
        {
            if (isDragging)
            {
                const int startSlot = inventory.getSlotIndex(*this);
                for (int i = 0; i < inventory.size; ++i)
                {
                    inventory.getSlot(i).isDragging = false;
                    if (inventory.getSlot(i).inventorySlot.getGlobalBounds().contains(
                        static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)))
                    {
                        const int targetSlot = inventory.getSlotIndex(inventory.getSlot(i));

                        //Adjust: Need to check which inventory belongs to which slot --> Sprint 2
                        Inventory::moveSlot(inventory, startSlot, inventory, targetSlot);
                        break;
                    }
                }
                isDragging = false; // Reset dragging
            }
        }
    }
}
