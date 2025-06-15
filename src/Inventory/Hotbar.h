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

    Slot getActiveSlot() const; // Returns the active slot in the hotbar

    void setActiveSlotIndex(int index, b2WorldId worldId, Entity::Player *); // Sets the active slot index in the hotbar
    std::shared_ptr<Item> handleAction() const;
    void handleActionPress() const;
    void handleActionRelease() const;
    void handleActionHold(float deltaTime) const;

    void drawActiveSlot(sf::RenderWindow& window, int windowHeight, int windowWidth);

private:
    sf::RectangleShape activeSlot; //Currently Selected Slot
    int activeSlotIndex {0}; // Index of the currently active slot in the hotbar
};

#endif
