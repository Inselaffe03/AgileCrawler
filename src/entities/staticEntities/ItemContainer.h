//
// Created by findus on 02.06.25.
//

#ifndef ITEMCONTAINER_H
#define ITEMCONTAINER_H
#include "StaticEntity.h"
#include "../../Items/Item.h"
#include "../../Inventory/Inventory.h"
#include "../../Inventory/InventoryManager.h"
#include <utility>

namespace Entity
{
    enum class CONTAINER_TYPE : unsigned short { DEFAULT, CHEST, LOOTBAG };

    class ItemContainer : public StaticEntity
    {
        CONTAINER_TYPE containerType;
        Inventory inventory;

    public:
        ItemContainer(int _inventorySize, int _inventoryRowLength, CONTAINER_TYPE _containerType);
        CONTAINER_TYPE getContainerType() const;
        void setItem(int pos, Item &item, int &amount);
        void clearItem(int pos);
        void clearAllItems();
        bool isEmpty();
        void openInventory();
        void closeInventory();
    };
}

#endif //ITEMCONTAINER_H
