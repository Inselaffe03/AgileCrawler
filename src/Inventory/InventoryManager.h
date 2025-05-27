#ifndef INVENTORYMANAGER_H
#define INVENTORYMANAGER_H
#include <map>
#include <string>

#include "Inventory.h"


class Inventory;

class InventoryManager {
public:
     static void addOrSetInventory(Inventory* inv, INVENTORY_TYPES); //Add new inventories or overwrite existing ones

    static const std::map<INVENTORY_TYPES, Inventory*>& getAllInventories();

    static void removeInventory(const INVENTORY_TYPES type) {
        OpenInventories.erase(type);
    }

private:
    static inline std::map<INVENTORY_TYPES , Inventory*> OpenInventories; //Inline --> will be defined later
};


#endif
