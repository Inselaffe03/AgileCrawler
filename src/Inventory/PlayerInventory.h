#ifndef PLAYERINVENTORY_H
#define PLAYERINVENTORY_H
#include "Inventory.h"
#include "SFML/Graphics/Font.hpp"
#include "SFML/Graphics/Text.hpp"

class PlayerInventory : public Inventory
{
public:
    using Inventory::Inventory;

    void drawSlots(sf::RenderWindow& window, sf::Event& event, int windowHeight, int windowWidth);

    void addGold(int amount);

    int getGold() const;

    void updateView(sf::RenderWindow& window);

private:
    int gold { 100 };
    sf::Font font;
    sf::Text label;
};

#endif
