#include "InventoryManager.h"

#include <stdexcept>

void InventoryManager::addOrSetInventory(Inventory *inv, const INVENTORY_TYPES type)
{
    if (nullptr == inv)
    {
        throw std::invalid_argument("Inventory Pointer shall not be null");
    }
    OpenInventories[type] = inv; // Add inventory if not exists, else overwrite the existing one
    inv->type = type; // Set the type of the inventory
}

const std::map<INVENTORY_TYPES, Inventory *>& InventoryManager::getAllInventories()
{
    return OpenInventories;
}


//Two separate loops to ensure that items are always rendered in front of the slots.
void InventoryManager::drawAllOpenInventories(sf::RenderWindow& window, sf::Event& event, const int windowHeight,
                                              const int windowWidth)
{
    //Two separate loops to ensure that items are always rendered in front of the slots.
    for (const auto& [type, inventory]: OpenInventories)
    {
        inventory->drawSlots(window, event, windowHeight, windowWidth);
    }
}


void InventoryManager::drawAllItems(sf::RenderWindow& window, const sf::Event& event, const int windowHeight,
                                    const int windowWidth)
{
    for (const auto& [type, inventory]: OpenInventories)
    {
        inventory->drawItems(window, event, windowHeight, windowWidth);
    }
}

Inventory *InventoryManager::getSpecificInventory(const INVENTORY_TYPES type)
{
    return OpenInventories.at(type);
}
