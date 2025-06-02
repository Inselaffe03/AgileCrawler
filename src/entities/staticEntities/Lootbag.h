#ifndef ITEMENTITY_H
#define ITEMENTITY_H
#include "StaticEntity.h"
#include "../../Inventory/Inventory.h"
#include "../../Items/Item.h"
#include "../../Inventory/InventoryManager.h"


namespace Entity
{
    class Lootbag : public StaticEntity
    {
        Inventory inventory;

    public:
        Lootbag(int _inventorySize, int _inventoryRowLength);
        void setItem(int pos, const Item& item, int amount);
        void clearItem(int pos);
        void clearAllItems();
        void openInventory();
        void closeInventory();
    };
}


#endif //ITEMENTITY_H
