#ifndef INVENTORY_H
#define INVENTORY_H
#include <vector>
#include <SFML/Graphics/RenderWindow.hpp>
#include "../Inventory/Slot.h"
#include "../Items/Item.h"
#include <random>
#include <iostream>

class Slot; // TODO Wieso muss man das hier angeben obwohls importiert ist?

enum INVENTORY_TYPES
{
    HOTBAR,
    PLAYER_INVENTORY,
    OTHER,
    NOT_OPENED, //Used if chests already have a set inventory but are not yet opened
};

class Inventory
{
    friend class InventoryManager; //Allows InventoryManager to change the Inventory type

protected:
    int rowLength;
    INVENTORY_TYPES type; // Type of the inventory. Used for positioning
    std::vector<Slot> slots;
    int slotSize { 50 };

    static std::vector<Item> items;

    void adjustInventoryPosition(int windowHeight, int windowWidth, float& xOffset, float& yOffset, int& leftPos,
                                 int& topPos) const;

public:

    static std::vector<Item> fillChest(int itemAmount)
    {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distr(1, 26);

        for (int i {0}; i < itemAmount; i++)
        {
            items.emplace_back(distr(gen));
        }

        return items;
    }

    static std::vector<int> itemsAmount()
    {
        std::vector<int> amount;
        std::random_device rd;
        std::mt19937 gen(rd());

        for (const auto& item : items)
        {
            if (item.type == "Potion")
            {
                std::uniform_int_distribution<> distr(1, 5);
                amount.emplace_back(distr(gen));
            }
            else if (item.type == "Ammo")
            {
                std::uniform_int_distribution<> distr(5, 30);
                amount.emplace_back(distr(gen));
            }
            else if (item.type == "Weapon" || item.type == "Shield")
            {
                amount.emplace_back(1);
            }
            else
            {
                std::cerr << "Item type is invalid" << std::endl;
            }
        }

        return amount;
    }

    const int size;

    Inventory() = delete;

    Inventory(int size, int rowLength, INVENTORY_TYPES type);

    ~Inventory();

    void drawSlots(sf::RenderWindow& window, sf::Event& event, int windowHeight, int windowWidth);

    void drawItems(sf::RenderWindow& window, const sf::Event& event, int windowHeight, int windowWidth);

    int getSlotIndex(const Slot& slot) const;

    Slot& getSlot(int index);

    //Static to allow different inventories to move items between each other
    static void moveSlot(const Inventory& fromInventory, int fromIndex, const Inventory& toInventory, int toIndex);

    bool isAnySlotDragging() const;
};

#endif
