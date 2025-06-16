#ifndef INVENTORYMANAGER_H
#define INVENTORYMANAGER_H
#include <map>
#include "Inventory.h"


class Inventory;

class InventoryManager
{
public:
    static void addOrSetInventory(Inventory *inv, INVENTORY_TYPES); //Add new inventories or overwrite existing ones

    static const std::map<INVENTORY_TYPES, Inventory *>& getAllInventories();

    static void removeInventory(const INVENTORY_TYPES type)
    { //Functionality needs to stay here, else OpenInventories would need to be public
        OpenInventories.erase(type);
    }

    static void drawAllOpenInventories(sf::RenderWindow& window, sf::Event& event, int windowHeight, int windowWidth);

    static void drawAllItems(sf::RenderWindow& window, const sf::Event& event, int windowHeight, int windowWidth);

    static Inventory *getSpecificInventory(INVENTORY_TYPES type);

private:
    static inline std::map<INVENTORY_TYPES, Inventory *> OpenInventories; //Inline --> will be defined later
};


#endif
