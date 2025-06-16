#ifndef HOTBAR_H
#define HOTBAR_H
#include "Inventory.h"
#include "box2d/id.h"
#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/Graphics/RenderWindow.hpp"

namespace Entity
{
    class Player;
}

class Hotbar : public Inventory
{
public:
    using Inventory::Inventory;
    static inline b2WorldId m_WorldId;

    Slot getActiveSlot() const; // Returns the active slot in the hotbar
    int getActiveSlotIndex() const;

    Hotbar(int size, int rowLength, INVENTORY_TYPES type, b2WorldId worldId);

    void setActiveSlotIndex(int index, b2WorldId worldId, Entity::Player *); // Sets the active slot index in the hotbar
    std::shared_ptr<Item> handleAction() const;
    void handleActionPress() const;
    void handleActionRelease() const;
    void handleActionHold(float deltaTime) const;

    void drawActiveSlot(sf::RenderWindow& window, int windowHeight, int windowWidth);

    bool checkForAmmo() const;

    void removeAmmo() const;

    void decreaseActiveItemAmount() const;

private:
    sf::RectangleShape activeSlot; //Currently Selected Slot
    int activeSlotIndex {2}; // Index of the currently active slot in the hotbar. Starting with middle slot
};

#endif
