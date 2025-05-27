#include "InventoryManager.h"

#include <stdexcept>

void InventoryManager::addOrSetInventory(Inventory* inv, INVENTORY_TYPES type)
{
    if (nullptr == inv)
    {
        throw std::invalid_argument("Inventory Pointer shall not be null");
    }
    OpenInventories[type] = inv; // Use the first slot's item name as the key
}

const std::map<INVENTORY_TYPES, Inventory*>& InventoryManager::getAllInventories()
{
    return OpenInventories;
}




