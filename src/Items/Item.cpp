#include "Item.h"

#include <iostream>


Item::Item(const int _id) : id(_id) {
    setAttributesById(_id);
}

Item::Item(const Item &_item) : id(_item.id) {
    setAttributesById(_item.id);
}

Item::Item(Item &&_item)  noexcept : id(_item.id){
    setAttributesById(_item.id);
}

void Item::setAttributesById(const int _id) {
    if (_id <= 23) //Weapons
    {
        texturePath = "../../assets/items_sprite.png";
    } else if (_id <= 27) //Potions
    {
        texturePath = "../../assets/potions_sprite.png";
    }

    if (_id == 1) {
        name = "Broad Sword";
        type = "Weapon";
        textureTopPos = 0;
        textureLeftPos = 0;
        textureWidth = 20;
        textureHeight = 88;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::EXTRA_DAMAGE, amountType::PERCENTAGE, 10);
    } else if (_id == 2) {
        name = "Great Axe";
        type = "Weapon";
        textureTopPos = 8;
        textureLeftPos = 52;
        textureWidth = 24;
        textureHeight = 76;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::EXTRA_DAMAGE, amountType::PERCENTAGE, 10);
    } else if (_id == 3) {
        name = "Hand Axe";
        type = "Weapon";
        textureTopPos = 12;
        textureLeftPos = 100;
        textureWidth = 20;
        textureHeight = 56;
        maxStackSize = 1;
    } else if (_id == 4) {
        name = "Green Staff";
        type = "Weapon";
        textureTopPos = 0;
        textureLeftPos = 156;
        textureWidth = 20;
        textureHeight = 88;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::POISON, amountType::CONSTANT, 5);
    } else if (_id == 5) {
        name = "Red Staff";
        type = "Weapon";
        textureTopPos = 0;
        textureLeftPos = 200;
        textureWidth = 20;
        textureHeight = 88;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::LIFE_STEAL, amountType::PERCENTAGE, 10);
    } else if (_id == 6) {
        name = "Advanced Red Staff";
        type = "Weapon";
        textureTopPos = 0;
        textureLeftPos = 252;
        textureWidth = 20;
        textureHeight = 88;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::LIFE_STEAL, amountType::PERCENTAGE, 20);
    } else if (_id == 7) {
        name = "Advanced Green Staff";
        type = "Weapon";
        textureTopPos = 0;
        textureLeftPos = 292;
        textureWidth = 20;
        textureHeight = 88;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::POISON, amountType::CONSTANT, 10);
    } else if (_id == 9) {
        name = "Gladius";
        type = "Weapon";
        textureTopPos = 148;
        textureLeftPos = 4;
        textureWidth = 12;
        textureHeight = 60;
        maxStackSize = 1;
    } else if (_id == 10) {
        name = "Round Wooden Shield";
        type = "Shield";
        textureTopPos = 152;
        textureLeftPos = 48;
        textureWidth = 56;
        textureHeight = 56;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::RESISTANCE, amountType::PERCENTAGE, 10);
    } else if (_id == 11) {
        name = "Oval Wooden Shield";
        type = "Shield";
        textureTopPos = 152;
        textureLeftPos = 128;
        textureWidth = 56;
        textureHeight = 56;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::RESISTANCE, amountType::PERCENTAGE, 15);
    } else if (_id == 12) {
        name = "Square Wooden Shield";
        type = "Shield";
        textureTopPos = 152;
        textureLeftPos = 216;
        textureWidth = 40;
        textureHeight = 56;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::RESISTANCE, amountType::PERCENTAGE, 20);
    } else if (_id == 13) {
        name = "Buster Sword";
        type = "Weapon";
        textureTopPos = 228;
        textureLeftPos = 4;
        textureWidth = 12;
        textureHeight = 60;
        maxStackSize = 1;
    } else if (_id == 14) {
        name = "Round Metal Shield";
        type = "Shield";
        textureTopPos = 220;
        textureLeftPos = 48;
        textureWidth = 56;
        textureHeight = 56;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::THORNS, amountType::PERCENTAGE, 10);
    } else if (_id == 15) {
        name = "Oval Metal Shield";
        type = "Shield";
        textureTopPos = 220;
        textureLeftPos = 128;
        textureWidth = 56;
        textureHeight = 56;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::THORNS, amountType::PERCENTAGE, 15);
    } else if (_id == 16) {
        name = "Square Metal Shield";
        type = "Shield";
        textureTopPos = 220;
        textureLeftPos = 216;
        textureWidth = 40;
        textureHeight = 56;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::THORNS, amountType::PERCENTAGE, 20);
    } else if (_id == 17) {
        name = "Ninjato";
        type = "Weapon";
        textureTopPos = 308;
        textureLeftPos = 4;
        textureWidth = 12;
        textureHeight = 60;
        maxStackSize = 1;
    } else if (_id == 18) {
        name = "Bow";
        type = "Weapon";
        textureTopPos = 312;
        textureLeftPos = 64;
        textureWidth = 24;
        textureHeight = 52;
        maxStackSize = 1;
    } else if (_id == 19) {
        name = "Arrow";
        type = "Ammo";
        textureTopPos = 320;
        textureLeftPos = 212;
        textureWidth = 52;
        textureHeight = 12;
        maxStackSize = 64;
    } else if (_id == 20) {
        name = "Rapier";
        type = "Weapon";
        textureTopPos = 388;
        textureLeftPos = 0;
        textureWidth = 20;
        textureHeight = 60;
        maxStackSize = 1;
    } else if (_id == 21) {
        name = "Longbow";
        type = "Weapon";
        textureTopPos = 388;
        textureLeftPos = 64;
        textureWidth = 24;
        textureHeight = 68;
        maxStackSize = 1;
    } else if (_id == 22) {
        name = "Crossbow";
        type = "Weapon";
        textureTopPos = 488;
        textureLeftPos = 64;
        textureWidth = 52;
        textureHeight = 46;
        maxStackSize = 1;
    } else if (_id == 23) {
        name = "Crossbow Bolt";
        type = "Ammo";
        textureTopPos = 504;
        textureLeftPos = 224;
        textureWidth = 40;
        textureHeight = 12;
        maxStackSize = 64;
    } else if (_id == 24) {
        name = "Regeneration Potion";
        type = "Potion";
        textureTopPos = 0;
        textureLeftPos = 0;
        textureWidth = 84;
        textureHeight = 135;
        maxStackSize = 16;
        m_effects.emplace_back(effectType::REGENERATION, amountType::CONSTANT, 10);
    } else if (_id == 25) {
        name = "Instant Heal Potion";
        type = "Potion";
        textureTopPos = 0;
        textureLeftPos = 108;
        textureWidth = 84;
        textureHeight = 135;
        maxStackSize = 16;
        m_effects.emplace_back(effectType::INSTANT_HEAL, amountType::CONSTANT, 40);
    } else if (_id == 26) {
        name = "Mana Regeneration Potion";
        type = "Potion";
        textureTopPos = 0;
        textureLeftPos = 209;
        textureWidth = 84;
        textureHeight = 135;
        maxStackSize = 16;
        m_effects.emplace_back(effectType::MANA_REGENERATION, amountType::CONSTANT, 10);
    } else if (_id == 27) {
        name = "Luck Potion";
        type = "Potion";
        textureTopPos = 0;
        textureLeftPos = 317;
        textureWidth = 84;
        textureHeight = 135;
        maxStackSize = 16;
        m_effects.emplace_back(effectType::LUCK, amountType::PERCENTAGE, 20);
    } else {
        std::cerr << "Item ID " << _id << " is invalid." << std::endl;
    }

    m_texture.loadFromFile(texturePath, sf::IntRect(textureLeftPos, textureTopPos, textureWidth, textureHeight));
    m_texture.setSmooth(true);
    m_sprite.setTexture(m_texture);
    m_sprite.setScale(.5f, .5f);
    m_sprite.setOrigin(m_sprite.getLocalBounds().width / 2.f, m_sprite.getLocalBounds().height / 2.f);
}

sf::Vector2f Item::getPosition() const {
    return m_sprite.getPosition();
}


///
/// @param window current window to draw to
/// @param posX x position relative to window. (relative to the centerpoint of the item)
/// @param posY y position relative to window. (relative to the centerpoint of the item)
void Item::render(sf::RenderWindow &window, const float posX, const float posY) {
    m_sprite.setPosition(posX, posY);
    window.draw(m_sprite);
}

std::string Item::getDisplayEffects() const {
    std::string displayEffects;
    for (const auto &effect: m_effects) {
        switch (effect.m_effectType) {
            case effectType::THORNS:
                displayEffects += "Thorns: " + std::to_string(effect.m_amount) + "%\n";
                break;
            case effectType::POISON:
                displayEffects += "Poison: " + std::to_string(effect.m_amount) + "\n";
                break;
            case effectType::RESISTANCE:
                displayEffects += "Resistance: " + std::to_string(effect.m_amount) + "%\n";
                break;
            case effectType::LUCK:
                displayEffects += "Luck: " + std::to_string(effect.m_amount) + "%\n";
                break;
            case effectType::REGENERATION:
                displayEffects += "Regeneration: " + std::to_string(effect.m_amount) + "\n";
                break;
            case effectType::INSTANT_HEAL:
                displayEffects += "Instant Heal: " + std::to_string(effect.m_amount) + "\n";
                break;
            case effectType::EXTRA_DAMAGE:
                displayEffects += "Extra Damage: " + std::to_string(effect.m_amount) + "%\n";
                break;
            case effectType::MANA_REGENERATION:
                displayEffects += "Mana Regeneration: " + std::to_string(effect.m_amount) + "\n";
                break;
            case effectType::LIFE_STEAL:
                displayEffects += "Life Steal: " + std::to_string(effect.m_amount) + "%\n";
                break;
            default:
                std::cerr << "Effect Type not in Display Function: " << static_cast<int>(effect.m_effectType) <<
                          std::endl;
                break;
        }
    }
    return displayEffects;
}

Item &Item::operator=(Item const &_item) {
    this->id = _item.id;
    this->setAttributesById(this->id);
    return *this;
}

Item &Item::operator=(Item &&_item)  noexcept {
    if (this == &_item) return *this;
    this->id = _item.id;
    this->setAttributesById(this->id);
    return *this;
}

