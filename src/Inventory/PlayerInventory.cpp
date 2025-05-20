#include "PlayerInventory.h"

//Derived from Inventory.
//Additional functionality:

// - Hotbar
// - Gold Counter
void PlayerInventory::drawSlots(sf::RenderWindow &window, sf::Event &event)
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

    xOffset = 0;
    yOffset = 0;
    for (int i { 0 }; i < size; i++)
    {
        slots[i].drawItem(xStart + xOffset, yStart + yOffset, 30, window, event);
        xOffset += 31;
        if ((i + 1) % rowLength == 0)
        {
            yOffset += 31;
            xOffset = 0;
        }
    }

    font.loadFromFile("../../assets/fonts/arial.ttf");
    label.setFont(font);
    label.setString("Gold: " + std::to_string(gold));
    label.setCharacterSize(12);
    label.setFillColor(sf::Color::Black);
    label.setPosition(240, 258);

    window.draw(label);
}

void PlayerInventory::addGold(int amount)
{
    gold += amount;
}

int PlayerInventory::getGold() const
{
    return gold;
}


