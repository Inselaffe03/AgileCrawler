#include "PlayerInventory.h"
//Derived from Inventory.
//Additional functionality:

// - Hotbar
// - Gold Counter
void PlayerInventory::drawSlots(sf::RenderWindow& window, sf::Event& event, int windowHeight, int windowWidth)
{
    const int slotSize = { (windowWidth / 4) / rowLength };
    float xOffset { 0 }; //Offset for next slot
    float yOffset { 0 }; //Offset for next row
    const int xStart { ((windowWidth) - (rowLength) * slotSize) / 2 }; //Start coordinate for x-axis
    const int yStart { ((windowHeight) - (size / rowLength) * slotSize) / 2 }; //Start coordinate for y-axis

    sf::RectangleShape inventoryBorder;
    inventoryBorder.setSize(sf::Vector2f(rowLength * slotSize + 30, size / rowLength * slotSize + 30));
    inventoryBorder.setPosition(xStart - 15, yStart - 15);
    inventoryBorder.setFillColor(sf::Color::White);
    inventoryBorder.setOutlineThickness(2.f);
    inventoryBorder.setOutlineColor(sf::Color::White);

    window.draw(inventoryBorder);

    for (int i { 0 }; i < size; i++)
    {
        slots[i].drawSlot(xStart + xOffset, yStart + yOffset, slotSize, window);
        xOffset += slotSize;
        if ((i + 1) % rowLength == 0)
        {
            yOffset += slotSize;
            xOffset = 0;
        }
    }

    xOffset = 0;
    yOffset = 0;
    for (int i { 0 }; i < size; i++)
    {
        slots[i].drawItem(xStart + xOffset, yStart + yOffset, slotSize, window, event);
        xOffset += slotSize;
        if ((i + 1) % rowLength == 0)
        {
            yOffset += slotSize;
            xOffset = 0;
        }
    }

    font.loadFromFile("../../assets/fonts/arial.ttf");
    label.setFont(font);
    label.setString("Gold: " + std::to_string(gold));
    label.setCharacterSize(14);
    label.setFillColor(sf::Color::Black);
    label.setPosition(xStart - 10, yStart + (size / rowLength) * slotSize);

    window.draw(label);
    if (event.type == sf::Event::Resized) {
        updateView(window);
    }
}

void PlayerInventory::addGold(int amount)
{
    gold += amount;
}

int PlayerInventory::getGold() const
{
    return gold;
}

void PlayerInventory::updateView(sf::RenderWindow& window) {
    sf::FloatRect visibleArea(0, 0, window.getSize().x, window.getSize().y);
    window.setView(sf::View(visibleArea));
}