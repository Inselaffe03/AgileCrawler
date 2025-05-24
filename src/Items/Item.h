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

    void render(sf::RenderWindow& window, float posX, float posY);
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
