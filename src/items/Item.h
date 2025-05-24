//
// Created by findus on 24.05.25.
//

#ifndef ITEM_H
#define ITEM_H
#include <string>

#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/Sprite.hpp"
#include "SFML/Graphics/Texture.hpp"

class Item
{//Just for testing, remove when real items are implemented
public:
    explicit Item(const int test_id) : id(test_id)
    {
    }

    Item() = default; //id 0 = empty slot
    int id { 0 }; //ID of the item
    int maxStackSize { 64 }; //Max stack size of the item
};

/*
class Item {
private:
    // item stuff
    int id;
    std::string name;
    int maxStackSize;
    // texture stuff
    std::string texturePath;
    int textureTopPos, textureLeftPos, textureWidth, textureHeigth;
    sf::Texture m_texture;
    sf::Sprite m_sprite;

public:
    Item();
    Item(const int _id, const std::string& _name, const int _maxStackSize, const std::string& _texturePath, int _textureTopPos, int _textureLeftPos, int _textureWidth, int _textureHeight);
    int getId() const;
    std::string getName() const;
    int getMaxStackSize() const;
    void render(sf::RenderWindow& window, const int posX, const int posY);
};
*/

#endif //ITEM_H
