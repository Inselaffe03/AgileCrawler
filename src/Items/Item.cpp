#include "Item.h"
#include <iostream>

#include "../Constants.h"
#include "box2d/math_functions.h"
#include <box2d/box2d.h>


Item::Item(const Items _id, std::string _name, const int _maxStackSize, const int _textureTopPos,
           const int _textureLeftPos, const int _textureWidth, const int _textureHeight,
           const int _price, ITEM_TYPE type) : textureTopPos(_textureTopPos), textureLeftPos(_textureLeftPos),
                               textureWidth(_textureWidth), textureHeight(_textureHeight), m_price(_price), id(_id),
                               name(std::move(_name)), maxStackSize(_maxStackSize), type(type)
{
    m_texture.loadFromFile(texturePath, sf::IntRect(textureLeftPos, textureTopPos, textureWidth, textureHeight));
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
/// @param posX x position relative to window. (relative to the centerpoint of the item)
/// @param posY y position relative to window. (relative to the centerpoint of the item)
void Item::render(sf::RenderWindow& window, const float posX, const float posY)
{
    m_sprite.setPosition(posX, posY);
    window.draw(m_sprite);
}

std::string Item::getDisplayEffects() const
{
    std::string displayEffects;
    for (const auto& effect: m_effects)
    {
        switch (effect.m_effectType)
        {
            case effectType::THORNS:
                displayEffects += "Thorns: +" + std::to_string(effect.m_amount) + "%\n";
                break;
            case effectType::POISON:
                displayEffects += "Poison: -" + std::to_string(effect.m_amount) + "HP / Sec\n";
                break;
            case effectType::RESISTANCE:
                displayEffects += "Resistance: +" + std::to_string(effect.m_amount) + "%\n";
                break;
            case effectType::LUCK:
                displayEffects += "Luck: +" + std::to_string(effect.m_amount) + "%\n";
                break;
            case effectType::REGENERATION:
                displayEffects += "Regeneration: +" + std::to_string(effect.m_amount) + "HP / Sec\n";
                break;
            case effectType::INSTANT_HEAL:
                displayEffects += "Instant Heal: +" + std::to_string(effect.m_amount) + "\n";
                break;
            case effectType::EXTRA_DAMAGE:
                displayEffects += "Extra Damage: +" + std::to_string(effect.m_amount) + "%\n";
                break;
            case effectType::MANA_REGENERATION:
                displayEffects += "Mana Regeneration: +" + std::to_string(effect.m_amount) + "HP / Sec\n";
                break;
            case effectType::LIFE_STEAL:
                displayEffects += "Life Steal: +" + std::to_string(effect.m_amount) + "%\n";
                break;
            default:
                std::cerr << "Effect Type not in Display Function: " << static_cast<int>(effect.m_effectType) <<
                        std::endl;
                break;
        }
    }
    return displayEffects;
}

std::string Item::getAdditionalDisplayInfo()
{
    return ""; //For some items, no additional info is needed
}

int Item::getPrice() const
{
    return m_price;
}

const std::string& Item::getTexturePath() const {
    return texturePath;
}

int Item::getTextureTopPos() const {
    return textureTopPos;
}

int Item::getTextureLeftPos() const {
    return textureLeftPos;
}

int Item::getTextureWidth() const {
    return textureWidth;
}

int Item::getTextureHeight() const {
    return textureHeight;
}
