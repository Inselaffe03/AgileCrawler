#include "Chest.h"

#include "../../Inventory/InventoryManager.h"

using namespace Entity;
Chest::Chest(int _inventorySize, int _inventoryRowLength, std::vector<Item> &_items, std::vector<int> &_amounts) :
    StaticEntity("../../assets/moving-items.png", 300, 20, 130, 130),
    inventory({_inventorySize, _inventoryRowLength, INVENTORY_TYPES::OTHER})
{
    assert(_items.size() == _amounts.size()); // numer of items and number of amounts must be equal!
    for (int i = 0; i < _items.size(); i++)
    {
        inventory.getSlot(i).setItem(_items[i]);
        inventory.getSlot(i).setAmount(_amounts[i]);
    }
}

void Chest::openInventory()
{
    InventoryManager::addOrSetInventory(&inventory, INVENTORY_TYPES::OTHER);
}

void Chest::closeInventory()
{
    InventoryManager::removeInventory(INVENTORY_TYPES::OTHER);
}

