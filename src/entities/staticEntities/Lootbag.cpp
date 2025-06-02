#include "Lootbag.h"

Entity::Lootbag::Lootbag(int _inventorySize, int _inventoryRowLength):
    StaticEntity("../../assets/moving-items.png", 300, 150, 130, 130),
    inventory(_inventorySize, _inventoryRowLength, INVENTORY_TYPES::OTHER)
{
}

void Entity::Lootbag::setItem(const int pos, const Item& item, const int amount)
{
    inventory.getSlot(pos).setItem(item);
    inventory.getSlot(pos).setAmount(amount);
}

void Entity::Lootbag::clearItem(const int pos)
{
    inventory.getSlot(pos).setItem({});
    inventory.getSlot(pos).setAmount(0);
}

void Entity::Lootbag::clearAllItems()
{
    for (int i = 0; i < inventory.size; i++)
    {
        clearItem(i);
    }
}
void Entity::Lootbag::openInventory()
{
    InventoryManager::addOrSetInventory(&inventory, INVENTORY_TYPES::OTHER);
}

void Entity::Lootbag::closeInventory()
{
    InventoryManager::removeInventory(INVENTORY_TYPES::OTHER);
}
