#include "Item.h"

#include <iostream>


Item::Item(const Items _id) : id(_id)
{
    setAttributesById(_id);
}

Item::Item(const Item& _item) : id(_item.id)
{
    setAttributesById(_item.id);
}

Item::Item(Item&& _item) noexcept : id(_item.id)
{
    setAttributesById(_item.id);
}

void Item::setAttributesById(const Items _id)
{
    //Resetting old item values to avoid wrong rendering / effect stacking
    name = "";
    texturePath = "";
    textureTopPos = 0;
    textureLeftPos = 0;
    textureWidth = 0;
    textureHeight = 0;
    maxStackSize = 0;
    m_effects.clear();
    m_sprite = sf::Sprite();

    if (_id == Items::None) //Empty Slots need anything else than being reset above
    {
        return;
        m_price = 0;
    }

    if (static_cast<int>(_id) <= 22) //Weapons
    {
        texturePath = "../../assets/items_sprite.png";
    }
    else if (static_cast<int>(_id) <= 26) //Potions
    {
        texturePath = "../../assets/potions_sprite.png";
    }

    if (_id == Items::BroadSword)
    {
        name = "Broad Sword";
        type = MELEEWEAPON;
        textureTopPos = 0;
        textureLeftPos = 0;
        textureWidth = 20;
        textureHeight = 88;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::EXTRA_DAMAGE, amountType::PERCENTAGE, 10);
        m_price = 200;
    }
    else if (_id == Items::GreatAxe)
    {
        name = "Great Axe";
        type = MELEEWEAPON;
        textureTopPos = 8;
        textureLeftPos = 52;
        textureWidth = 24;
        textureHeight = 76;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::EXTRA_DAMAGE, amountType::PERCENTAGE, 10);
        m_price = 200;
    }
    else if (_id == Items::HandAxe)
    {
        name = "Hand Axe";
        type = MELEEWEAPON;
        textureTopPos = 12;
        textureLeftPos = 100;
        textureWidth = 20;
        textureHeight = 56;
        maxStackSize = 1;
        m_price = 100;
    }
    else if (_id == Items::GreenStaff)
    {
        name = "Green Staff";
        type = RANGEDWEAPON;
        textureTopPos = 0;
        textureLeftPos = 156;
        textureWidth = 20;
        textureHeight = 88;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::POISON, amountType::CONSTANT, 5);
        m_price = 200;
    }
    else if (_id == Items::RedStaff)
    {
        name = "Red Staff";
        type = RANGEDWEAPON;
        textureTopPos = 0;
        textureLeftPos = 200;
        textureWidth = 20;
        textureHeight = 88;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::LIFE_STEAL, amountType::PERCENTAGE, 10);
        m_price = 200;
    }
    else if (_id == Items::AdvancedRedStaff)
    {
        name = "Advanced Red Staff";
        type = RANGEDWEAPON;
        textureTopPos = 0;
        textureLeftPos = 252;
        textureWidth = 20;
        textureHeight = 88;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::LIFE_STEAL, amountType::PERCENTAGE, 20);
        m_price = 300;
    }
    else if (_id == Items::AdvancedGreenStaff)
    {
        name = "Advanced Green Staff";
        type = RANGEDWEAPON;
        textureTopPos = 0;
        textureLeftPos = 292;
        textureWidth = 20;
        textureHeight = 88;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::POISON, amountType::CONSTANT, 10);
        m_price = 300;
    }
    else if (_id == Items::Gladius)
    {
        name = "Gladius";
        type = MELEEWEAPON;
        textureTopPos = 148;
        textureLeftPos = 4;
        textureWidth = 12;
        textureHeight = 60;
        maxStackSize = 1;
        m_price = 300;
    }
    else if (_id == Items::RoundWoodenShield)
    {
        name = "Round Wooden Shield";
        type = SHIELD;
        textureTopPos = 152;
        textureLeftPos = 48;
        textureWidth = 56;
        textureHeight = 56;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::RESISTANCE, amountType::PERCENTAGE, 10);
        m_price = 50;
    }
    else if (_id == Items::OvalWoodenShield)
    {
        name = "Oval Wooden Shield";
        type = SHIELD;
        textureTopPos = 152;
        textureLeftPos = 128;
        textureWidth = 56;
        textureHeight = 56;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::RESISTANCE, amountType::PERCENTAGE, 15);
        m_price = 100;
    }
    else if (_id == Items::SquareWoodenShield)
    {
        name = "Square Wooden Shield";
        type = SHIELD;
        textureTopPos = 152;
        textureLeftPos = 216;
        textureWidth = 40;
        textureHeight = 56;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::RESISTANCE, amountType::PERCENTAGE, 20);
        m_price = 100;
    }
    else if (_id == Items::BusterSword)
    {
        name = "Buster Sword";
        type = MELEEWEAPON;
        textureTopPos = 228;
        textureLeftPos = 4;
        textureWidth = 12;
        textureHeight = 60;
        maxStackSize = 1;
        m_price = 100;
    }
    else if (_id == Items::RoundMetalShield)
    {
        name = "Round Metal Shield";
        type = SHIELD;
        textureTopPos = 220;
        textureLeftPos = 48;
        textureWidth = 56;
        textureHeight = 56;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::THORNS, amountType::PERCENTAGE, 10);
        m_price = 200;
    }
    else if (_id == Items::OvalMetalShield)
    {
        name = "Oval Metal Shield";
        type = SHIELD;
        textureTopPos = 220;
        textureLeftPos = 128;
        textureWidth = 56;
        textureHeight = 56;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::THORNS, amountType::PERCENTAGE, 15);
        m_price = 200;
    }
    else if (_id == Items::SquareMetalShield)
    {
        name = "Square Metal Shield";
        type = SHIELD;
        textureTopPos = 220;
        textureLeftPos = 216;
        textureWidth = 40;
        textureHeight = 56;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::THORNS, amountType::PERCENTAGE, 20);
        m_price = 200;
    }
    else if (_id == Items::Ninjato)
    {
        name = "Ninjato";
        type = MELEEWEAPON;
        textureTopPos = 308;
        textureLeftPos = 4;
        textureWidth = 12;
        textureHeight = 60;
        maxStackSize = 1;
        m_price = 166;
    }
    else if (_id == Items::Bow)
    {
        name = "Bow";
        type = RANGEDWEAPON;
        textureTopPos = 312;
        textureLeftPos = 64;
        textureWidth = 24;
        textureHeight = 52;
        maxStackSize = 1;
        m_price = 100;
    }
    else if (_id == Items::Arrow)
    {
        name = "Arrow";
        type = AMMO;
        textureTopPos = 320;
        textureLeftPos = 212;
        textureWidth = 52;
        textureHeight = 12;
        maxStackSize = 64;
        m_price = 33;
    }
    else if (_id == Items::Rapier)
    {
        name = "Rapier";
        type = MELEEWEAPON;
        textureTopPos = 388;
        textureLeftPos = 0;
        textureWidth = 20;
        textureHeight = 60;
        maxStackSize = 1;
        m_price = 144;
    }
    else if (_id == Items::Longbow)
    {
        name = "Longbow";
        type = RANGEDWEAPON;
        textureTopPos = 388;
        textureLeftPos = 64;
        textureWidth = 24;
        textureHeight = 68;
        maxStackSize = 1;
        m_price = 250;
    }
    else if (_id == Items::Crossbow)
    {
        name = "Crossbow";
        type = RANGEDWEAPON;
        textureTopPos = 488;
        textureLeftPos = 64;
        textureWidth = 52;
        textureHeight = 46;
        maxStackSize = 1;
        m_price = 250;
    }
    else if (_id == Items::CrossbowBolt)
    {
        name = "Crossbow Bolt";
        type = AMMO;
        textureTopPos = 504;
        textureLeftPos = 224;
        textureWidth = 40;
        textureHeight = 12;
        maxStackSize = 64;
        m_price = 33;
    }
    else if (_id == Items::RegenerationPotion)
    {
        name = "Regeneration Potion";
        type = POTION;
        textureTopPos = 0;
        textureLeftPos = 0;
        textureWidth = 84;
        textureHeight = 135;
        maxStackSize = 16;
        m_effects.emplace_back(effectType::REGENERATION, amountType::CONSTANT, 10);
        m_price = 8;
    }
    else if (_id == Items::InstantHealPotion)
    {
        name = "Instant Heal Potion";
        type = POTION;
        textureTopPos = 0;
        textureLeftPos = 108;
        textureWidth = 84;
        textureHeight = 135;
        maxStackSize = 16;
        m_effects.emplace_back(effectType::INSTANT_HEAL, amountType::CONSTANT, 40);
        m_price = 12;
    }
    else if (_id == Items::ManaRegenerationPotion)
    {
        name = "Mana Regeneration Potion";
        type = POTION;
        textureTopPos = 0;
        textureLeftPos = 209;
        textureWidth = 84;
        textureHeight = 135;
        maxStackSize = 16;
        m_effects.emplace_back(effectType::MANA_REGENERATION, amountType::CONSTANT, 10);
        m_price = 8;
    }
    else if (_id == Items::LuckPotion)
    {
        name = "Luck Potion";
        type = POTION;
        textureTopPos = 0;
        textureLeftPos = 317;
        textureWidth = 84;
        textureHeight = 135;
        maxStackSize = 16;
        m_effects.emplace_back(effectType::LUCK, amountType::PERCENTAGE, 20);
        m_price = 42;
    }
    else
    {
        std::cerr << "Item Index " << static_cast<int>(_id) << " is invalid." << std::endl;
    }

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


Item& Item::operator=(Item const& _item)
{
    this->id = _item.id;
    this->setAttributesById(this->id);
    return *this;
}

Item& Item::operator=(Item&& _item) noexcept
{
    if (this == &_item)
        return *this;
    this->id = _item.id;
    this->setAttributesById(this->id);
    return *this;
}

int Item::getPrice() const
{
    return m_price;
}