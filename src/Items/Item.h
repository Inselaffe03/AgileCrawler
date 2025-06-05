#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <vector>
#include "Effects.h"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/Sprite.hpp"
#include "SFML/Graphics/Texture.hpp"

class Item {
protected:
    // texture stuff
    std::string texturePath;
    int textureTopPos{}, textureLeftPos{}, textureWidth{}, textureHeight{};
    sf::Texture m_texture;
    sf::Sprite m_sprite;
    std::vector<Effects> m_effects;

public:
    int id{0}; //ID of the item
    std::string name;
    int maxStackSize{64}; //Max stack size of the item
    std::string type;

    explicit Item(int _id);
    Item(Item const &_item);
    Item(Item &&_item) noexcept;

    void setAttributesById(int _id);

    Item() = default; //id 0 = empty slot

    sf::Vector2f getPosition() const;

    void render(sf::RenderWindow &window, float posX, float posY);

    std::string getDisplayEffects() const;

    Item &operator=(Item const &_item);
    Item &operator=(Item &&_item) noexcept;

};

#endif
