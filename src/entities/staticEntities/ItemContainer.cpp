#include "ItemContainer.h"
#include "../../Inventory/InventoryManager.h"
#include "../../Items/ItemFactory.h"

using namespace Entity;

ItemContainer::ItemContainer(const int _inventorySize, const int _inventoryRowLength, const CONTAINER_TYPE _containerType) :
    containerType(_containerType),
    inventory(_inventorySize, _inventoryRowLength, INVENTORY_TYPES::OTHER)
{
    switch (_containerType)
    {
    case CONTAINER_TYPE::DEFAULT:
        setTexture("../../assets/moving-items.png", 150, 150, 130, 130);
        break;
    case CONTAINER_TYPE::CHEST:
        setTexture("../../assets/moving-items.png", 300, 20, 130, 130);
        break;
    case CONTAINER_TYPE::LOOTBAG:
        setTexture("../../assets/moving-items.png", 300, 150, 130, 130);
        break;
    }
}

CONTAINER_TYPE ItemContainer::getContainerType() const
{
    return containerType;
}

void ItemContainer::setItem(const int pos, const std::shared_ptr<Item>& item, const int amount)
{
    inventory.getSlot(pos).setItem(item);
    inventory.getSlot(pos).setAmount(amount);
}
void ItemContainer::setRandomItems(const int amount)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distr(1, 26);
    std::uniform_real_distribution<> distr2(0, 1);

    for (int i = 0; i < amount; i++)
    {
        inventory.getSlot(i).setItem(ItemFactory::createItem(static_cast<Items>(distr(gen))));
        inventory.getSlot(i).setAmount(ceil(inventory.getSlot(i).getItem()->maxStackSize * distr2(gen)));
    }

}
void ItemContainer::clearItem(const int pos)
{
    inventory.getSlot(pos).setItem(ItemFactory::createItem(Items::None));
    inventory.getSlot(pos).setAmount(0);
}

void ItemContainer::clearAllItems()
{
    for (int i = 0; i < inventory.size; i++)
    {
        clearItem(i);
    }
}

void ItemContainer::openInventory()
{
    InventoryManager::addOrSetInventory(&inventory, INVENTORY_TYPES::OTHER);
}

void ItemContainer::closeInventory()
{
    InventoryManager::removeInventory(INVENTORY_TYPES::OTHER);
}

bool ItemContainer::isEmpty() {
    for (int i = 0; i < inventory.size; i++) {
        if (inventory.getSlot(i).hasItem) {
            return false;
        }
    }
    return true;
}

void ItemContainer::setAllItems(const std::vector<std::shared_ptr<Item> >& _items, const std::vector<int>& _amounts)
{
    clearAllItems();
    for (int i = 0; i < _items.size(); i++) {
        setItem(i, _items[i], _amounts[i]);
    }
}
