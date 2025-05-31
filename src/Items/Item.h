#ifndef ITEM_H
#define ITEM_H
#include <string>

#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/Sprite.hpp"
#include "SFML/Graphics/Texture.hpp"

class Item
{
protected:
    // texture stuff
    std::string texturePath;
    int textureTopPos {}, textureLeftPos {}, textureWidth {}, textureHeight {};
    sf::Texture m_texture;
    sf::Sprite m_sprite;

public:
    int id { 0 }; //ID of the item
    std::string name;
    int maxStackSize { 64 }; //Max stack size of the item
    explicit Item(int _id);

    void setAttributesById(int _id);

    Item() = default; //id 0 = empty slot

    sf::Vector2f getPosition() const;

    void render(sf::RenderWindow& window, float posX, float posY);
};

#endif
