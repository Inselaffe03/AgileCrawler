//
// Created by findus on 24.05.25.
//

#include "Item.h"

#include <utility>

Item::Item(const int _id) : Item(_id, "test", 16, "../../assets/moving-items.png", 0, 0, 128, 128)
{
}

Item::Item(const int _id, std::string _name, const int _maxStackSize, std::string _texturePath, int _textureTopPos,
           const int _textureLeftPos, int _textureWidth, int _textureHeight) :
    texturePath(std::move(_texturePath)), textureTopPos(_textureTopPos), textureLeftPos(_textureLeftPos),
    textureWidth(_textureWidth), textureHeigth(_textureHeight), id(_id), name(std::move(_name)),
    maxStackSize(_maxStackSize)
{
    m_texture.loadFromFile(texturePath, sf::IntRect(textureTopPos, textureLeftPos, textureWidth, textureHeigth));
    m_texture.setSmooth(true);
    m_sprite.setTexture(m_texture);
    m_sprite.setScale(1, 1);
    m_sprite.setOrigin(m_sprite.getLocalBounds().width / 2.f, m_sprite.getLocalBounds().height / 2.f);

}

void Item::render(sf::RenderWindow& window, const float posX, const float posY)
{
    m_sprite.setPosition(posX, posY);
    window.draw(m_sprite);
}


/*
Item::Item() :
    id(0), name(""), maxStackSize(16), texturePath("../../assets/moving-items.png"), textureTopPos(0),
    textureLeftPos(0), textureWidth(32), textureHeigth(32)
{
}

Item::Item(const int _id, const std::string& _name, const int _maxStackSize, const std::string& _texturePath,
           const int _textureTopPos, const int _textureLeftPos, const int _textureWidth, const int _textureHeight) :
    id(_id), name(_name), maxStackSize(_maxStackSize), texturePath(_texturePath), textureTopPos(_textureTopPos),
    textureLeftPos(_textureLeftPos), textureWidth(_textureWidth), textureHeigth(_textureHeight)
{
    m_texture.loadFromFile(texturePath, sf::IntRect(textureTopPos, textureLeftPos, textureWidth, textureHeigth));
    m_texture.setSmooth(true);
    m_sprite.setTexture(m_texture);
    m_sprite.setScale(1, 1);
    m_sprite.setOrigin(m_sprite.getLocalBounds().width / 2.f, m_sprite.getLocalBounds().height / 2.f);
}

int Item::getId() const
{
    return id;
}

std::string Item::getName() const
{
    return name;
}

int Item::getMaxStackSize() const
{
    return maxStackSize;
}

void Item::render(sf::RenderWindow& window, const int posX, const int posY)
{
    m_sprite.setPosition(posX, posY);
    window.draw(m_sprite);
}
*/
