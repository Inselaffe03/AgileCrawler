#include "PlayerInventory.h"
//Derived from Inventory.
//Additional functionality:
#include "InventoryManager.h"

void PlayerInventory::drawGold(sf::RenderWindow& window, const int windowHeight, const int windowWidth)
{
    int leftPos { 0 }; //Start coordinate for x-axis
    const int topPos { (windowHeight - size / rowLength * slotSize) / 2 }; //Start coordinate for y-axis

    if (InventoryManager::getAllInventories().size() == 3)
    {
        leftPos = (windowWidth - rowLength * slotSize) / 4;
    }
    else
    {
        leftPos = (windowWidth - rowLength * slotSize) / 2;
    }

    font.loadFromFile("../../assets/fonts/arial.ttf");
    label.setFont(font);
    label.setString("Gold: " + std::to_string(gold));
    label.setCharacterSize(14);
    label.setFillColor(sf::Color::Black);
    label.setPosition(leftPos - 10, topPos + (size / rowLength) * slotSize);

    window.draw(label);
}

void PlayerInventory::addGold(const int amount)
{
    gold += amount;
}

int PlayerInventory::getGold() const
{
    return gold;
}

void PlayerInventory::drawSlots(sf::RenderWindow& window, sf::Event& event, int windowHeight, int windowWidth)
{
    Inventory::drawSlots(window, event, windowHeight, windowWidth);
    drawGold(window, windowHeight, windowWidth);
}

