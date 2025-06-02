#ifndef CHEST_H
#define CHEST_H
#include "StaticEntity.h"
#include "../../Inventory/Inventory.h"

namespace Entity
{
    class Chest : public Entity::StaticEntity
    {
        Inventory inventory;

    public:
        Chest(int _inventorySize, int _inventoryRowLength);
        Chest(const Chest& other) = delete;
        Chest& operator=(const Chest& other) = delete;

        void openInventory();
    };
}


#endif //CHEST_H
