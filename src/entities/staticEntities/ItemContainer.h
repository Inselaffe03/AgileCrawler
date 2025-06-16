#ifndef ITEMCONTAINER_H
#define ITEMCONTAINER_H
#include "StaticEntity.h"
#include "../../Inventory/Inventory.h"
#include "../../Items/Item.h"

namespace Entity
{
    enum class CONTAINER_TYPE : unsigned short { IRON_CHEST, GOLD_CHEST, LOOTBAG };

    enum class CONTAINER_STATE : unsigned short {CLOSED, OPEN, OPEN_EXCLAMATION, OPEN_QUESTION};

    class ItemContainer final : public StaticEntity
    {
        CONTAINER_TYPE containerType;
        Inventory inventory;
    public:
        CONTAINER_STATE containerState {CONTAINER_STATE::CLOSED};

        bool wasOpenedByPlayer = false;

        ItemContainer(int _inventorySize, int _inventoryRowLength, CONTAINER_TYPE _containerType);
        ///
        /// \return type of the container
        CONTAINER_TYPE getContainerType() const;

        /// Set all Items in an inventory, clears the inventory.
        /// \param _items the items to add to the inventory
        /// \param _amounts the amounts of the items
        void setAllItems(const std::vector<std::shared_ptr<Item> >& _items, const std::vector<int>& _amounts);

        /// sets a specific item at a specific position, with a specific amount
        /// \param pos
        /// \param item
        /// \param amount
        void setItem(int pos, const std::shared_ptr<Item>& item, int amount);

        void setRandomItems(int amount);

        /// removes the item at the position
        /// \param pos
        void clearItem(int pos);

        /// removes all items
        void clearAllItems();

        ///
        /// \return weather the container is empty
        bool isEmpty();

        /// add inventory to the inventoryHandlers list of inventories to render
        void openInventory();

        /// remove inventory from the inventoryHandlers list of inventories to render
        static void closeInventory();

        /// update texture depending on type and state
        void updateSprite();

        std::vector<std::shared_ptr<Item>> getAllItems();

        std::vector<int> getItemAmounts();
    };
}

#endif //ITEMCONTAINER_H
