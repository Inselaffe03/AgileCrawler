#include "Slot.h"

#include <iostream>
#include <sstream>

#include "InventoryManager.h"

void Slot::setItem(const Item& item)
{
    //Set the item in the slot
    this->item = item;
    if (item.id != Items::None) //Check if the item is empty
    {
        hasItem = true;
    }
    else
    {
        hasItem = false;
    }
}

void Slot::setAmount(const int amount)
{
    //Set the amount of the item in the slot
    if (amount <= this->item.maxStackSize)
    {
        this->amount = amount;
    }
    else
    {
        this->amount = this->item.maxStackSize;
    }
}

Item Slot::getItem() const
{
    //Get the item in the slot
    return item;
}

int Slot::getAmount() const
{
    //Get the amount of the item in the slot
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
        static sf::Clock hoverClock;
        static const Slot *lastHoveredSlot { nullptr };

        const sf::Vector2i mousePos = sf::Mouse::getPosition(window);

        if (!isDragging)
        {
            item.render(window, x + SlotSize / 2, y + SlotSize / 2);
        }

        if (inventorySlot.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)))
        {
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
            {
                if (!inventory.isAnySlotDragging())
                {
                    isDragging = true;
                    dragOffset = {
                    mousePos.x - static_cast<int>(item.getPosition().x),
                    mousePos.y - static_cast<int>(item.getPosition().y)
                    };
                }
            }
            else
            {
                if (lastHoveredSlot != this)
                {
                    hoverClock.restart();
                    lastHoveredSlot = this;
                }

                if (hoverClock.getElapsedTime().asSeconds() > 1.0f)
                {
                    //Hover Effect to display item information
                    std::string itemInfo = item.name + "\n" + item.getDisplayEffects() + "Amount: " + std::to_string(
                                               amount);
                    std::istringstream iss(itemInfo);
                    std::string line;
                    int lineCounter = 0;
                    float maxLineWidth = 0.0f;
                    font.loadFromFile("../../assets/fonts/arial.ttf");
                    label.setFont(font);
                    label.setCharacterSize(16);
                    label.setFillColor(sf::Color::Black);
                    while (std::getline(iss, line))
                    {
                        label.setString(line);
                        if (float lineWidth = label.getLocalBounds().width; lineWidth > maxLineWidth)
                            maxLineWidth = lineWidth;
                        ++lineCounter;
                    }
                    constexpr int lineHeight = 20;
                    constexpr int horizontalPadding = 16;
                    constexpr int verticalPadding = 8;

                    float hoverWidth = maxLineWidth + horizontalPadding;
                    float hoverHeight = lineCounter * lineHeight + verticalPadding;

                    sf::RectangleShape hoverRect(sf::Vector2f(hoverWidth, hoverHeight));
                    hoverRect.setFillColor(sf::Color(220, 220, 220, 220));
                    hoverRect.setOutlineThickness(1.f);
                    hoverRect.setOutlineColor(sf::Color::Black);
                    hoverRect.setPosition(x, y - hoverHeight);
                    window.draw(hoverRect);

                    iss.clear();
                    iss.seekg(0);
                    int currentLineHeight = 0;
                    while (std::getline(iss, line))
                    {
                        label.setString(line);
                        label.setPosition(x + horizontalPadding / 2,
                                          y - hoverHeight + verticalPadding / 2 + currentLineHeight);
                        window.draw(label);
                        currentLineHeight += lineHeight;
                    }
                }
            }
        }
        else
        {
            if (lastHoveredSlot == this)
            {
                lastHoveredSlot = nullptr;
            }
        }

        if (isDragging)
        {
            item.render(window, static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
        }
        else
        {
            item.render(window, x + SlotSize / 2, y + SlotSize / 2);
        }

        if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left)
        {
            if (isDragging)
            {
                const int startSlot = inventory.getSlotIndex(*this);
                auto allInventories = InventoryManager::getAllInventories();
                for (const auto& [type, inv]: allInventories)
                {
                    for (int i = 0; i < inv->size; ++i)
                    {
                        inv->getSlot(i).isDragging = false;
                        if (inv->getSlot(i).inventorySlot.getGlobalBounds().contains(
                            static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)))
                        {
                            Inventory::moveSlot(inventory, startSlot, *inv, i);
                            break;
                        }
                    }
                }
                isDragging = false; //Reset the dragging state properly
            }
        }
    }
}
