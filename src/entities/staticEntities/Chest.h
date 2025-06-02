#ifndef CHEST_H
#define CHEST_H
#include <cassert>
#include "StaticEntity.h"
#include "../../Inventory/Inventory.h"
#include "../../Inventory/InventoryManager.h"

namespace Entity
{
    class Chest : public Entity::StaticEntity
    {
        Inventory inventory;

    public:
        Chest(int _inventorySize, int _inventoryRowLength, std::vector<Item> &_items, std::vector<int> &_amounts);
        Chest(const Chest& other) = delete;
        Chest& operator=(const Chest& other) = delete;

        void openInventory();
        void closeInventory();
    };
}


#endif //CHEST_H
