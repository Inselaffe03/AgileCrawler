//
// Created by findus on 24.05.25.
//

#include "Item.h"

#include <utility>

Item::Item(const int _id) :
    Item(_id, "test", 16, "../../assets/moving-items.png", 20, 20, 130, 130)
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
    m_sprite.setScale(.5f, .5f);
    m_sprite.setOrigin(m_sprite.getLocalBounds().width / 2.f, m_sprite.getLocalBounds().height / 2.f);
}

sf::Vector2f Item::getPosition() const
{
    return m_sprite.getPosition();
}

///
/// @param window current window to draw to
/// @param posX x position relative to window. (relative to centerpoint of item)
/// @param posY y position relative to window. (relative to centerpoint of item)
void Item::render(sf::RenderWindow& window, const float posX, const float posY)
{
    m_sprite.setPosition(posX, posY);
    window.draw(m_sprite);
}
