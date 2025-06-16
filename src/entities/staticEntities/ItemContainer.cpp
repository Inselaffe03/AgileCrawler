#include "ItemContainer.h"
#include "../../Inventory/InventoryManager.h"
#include "../../Items/ItemFactory.h"
#include "../../Settings/AudioManager.h"

using namespace Entity;

ItemContainer::ItemContainer(const int _inventorySize, const int _inventoryRowLength, const CONTAINER_TYPE _containerType) :
    containerType(_containerType),
    inventory(_inventorySize, _inventoryRowLength, INVENTORY_TYPES::OTHER)
{
    switch (containerType) {
        case CONTAINER_TYPE::IRON_CHEST:
            addTexture("../../assets/chest/Chest_Iron_Closed.png", 0, 0, 84, 56);
            addTexture("../../assets/chest/Chest_Iron_Open.png", 0, 0, 84, 56);
            addTexture("../../assets/chest/Chest_Iron_Open_Exclamation_mark.png", 0, 0, 84, 72);
            addTexture("../../assets/chest/Chest_Iron_Open_Question_mark.png", 0, 0, 84, 72);
            break;
        case CONTAINER_TYPE::GOLD_CHEST:
            addTexture("../../assets/chest/Chest_Gold_Closed.png", 0, 0, 84, 56);
            addTexture("../../assets/chest/Chest_Gold_Open.png", 0, 0, 84, 56);
            addTexture("../../assets/chest/Chest_Gold_Open_Exclamation_mark.png", 0, 0, 84, 72);
            addTexture("../../assets/chest/Chest_Gold_Open_Question_mark.png", 0, 0, 84, 72);
            break;
        case CONTAINER_TYPE::LOOTBAG:
            addTexture("../../assets/chest/Chest_Enemy_Drop.png", 0, 0, 60, 44);
            break;
    }
    updateSprite();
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
    if (!wasOpenedByPlayer) {
        AudioManager::getInstance().playSound("chest_open");
        wasOpenedByPlayer = true;

        if (containerType == CONTAINER_TYPE::LOOTBAG)
            AudioManager::getInstance().playSound("chest_open");
        else
            AudioManager::getInstance().playSound("chest_open");

        if (containerType == CONTAINER_TYPE::IRON_CHEST || containerType == CONTAINER_TYPE::GOLD_CHEST) {
                containerState = CONTAINER_STATE::OPEN;
                updateSprite();
        }
    }
    InventoryManager::addOrSetInventory(&inventory, INVENTORY_TYPES::OTHER);
}

void ItemContainer::closeInventory()
{
    AudioManager::getInstance().playSound("chest_close");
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
    std::cout << "There are " << _items.size() << " Items and " << _amounts.size() << " Amounts" << std::endl;
    for (int i = 0; i < _items.size(); i++) {
        setItem(i, _items[i], _amounts[i]);
    }
}

void ItemContainer::updateSprite()
{
    switch (containerType)
    {
        case CONTAINER_TYPE::IRON_CHEST:
        case CONTAINER_TYPE::GOLD_CHEST:
            switch (containerState) {
                case CONTAINER_STATE::CLOSED:
                    setCurrentTextureIndex(0);
                    break;
                case CONTAINER_STATE::OPEN:
                    setCurrentTextureIndex(1);
                    break;
                case CONTAINER_STATE::OPEN_EXCLAMATION:
                    setCurrentTextureIndex(2);
                    break;
                case CONTAINER_STATE::OPEN_QUESTION:
                    setCurrentTextureIndex(3);
                    break;
            }
            break;
        case CONTAINER_TYPE::LOOTBAG:
            setCurrentTextureIndex(0);
            break;
    }
}

std::vector<std::shared_ptr<Item>> ItemContainer::getAllItems()
{
    std::vector<std::shared_ptr<Item>> items;
    for (int i {0}; i<inventory.size; i++)
    {
        if (inventory.getSlot(i).hasItem)
        {
            items.push_back(inventory.getSlot(i).getItem());
        }
    }
    return items;
}

std::vector<int> ItemContainer::getItemAmounts()
{
    std::vector<int> itemAmounts;
    for (int i {0}; i<inventory.size; i++)
    {
        if (inventory.getSlot(i).hasItem)
        {
            std::cout << "Slot " << i << " has an item and amounts will be pushed" << std::endl;
            itemAmounts.push_back(inventory.getSlot(i).getAmount());
        }
    }
    return itemAmounts;
}
