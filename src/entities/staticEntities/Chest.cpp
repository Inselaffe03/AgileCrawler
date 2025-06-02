#include "Chest.h"

#include "../../Inventory/InventoryManager.h"

using namespace Entity;
Chest::Chest(int _inventorySize, int _inventoryRowLength) :
    StaticEntity("../../assets/moving-items.png", 300, 20, 130, 130),
    inventory({_inventorySize, _inventoryRowLength, INVENTORY_TYPES::OTHER})
{
}

void Chest::openInventory()
{
    InventoryManager::addOrSetInventory(&inventory, INVENTORY_TYPES::OTHER);
}
