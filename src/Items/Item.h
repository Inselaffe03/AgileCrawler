//
// Created by findus on 24.05.25.
//

#ifndef ITEM_H
#define ITEM_H
#include <string>
#include <utility>
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/Sprite.hpp"
#include "SFML/Graphics/Texture.hpp"

class Item
{
protected:
    // texture stuff
    std::string texturePath;
    int textureTopPos, textureLeftPos, textureWidth, textureHeigth;
    sf::Texture m_texture;
    sf::Sprite m_sprite;

public:
    int id{0}; //ID of the item
    std::string name;
    int maxStackSize{64}; //Max stack size of the item
    explicit Item(int _id);
    Item(int _id, std::string  _name, int _maxStackSize, std::string  _texturePath, int _textureTopPos,
         int _textureLeftPos, int _textureWidth, int _textureHeight);
    Item() = default; //id 0 = empty slot

    sf::Vector2f getPosition() const;

    void render(sf::RenderWindow& window, float posX, float posY);
};

#endif //ITEM_H
