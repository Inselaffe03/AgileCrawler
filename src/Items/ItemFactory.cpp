#include "ItemFactory.h"

#include "Item.h"
#include "MeleeWeapon.h"
#include "Potions.h"
#include "RangedWeapons.h"
#include "StaffWeapons.h"


std::shared_ptr<Item> ItemFactory::createItem(Items _id)
{
    std::string name;
    int textureTopPos, textureLeftPos, textureWidth, textureHeight, maxStackSize, m_price, damage, duration;
    sf::IntRect normalBow, chargedBow;
    float range, velocity;
    std::vector<Effects> m_effects;
    ITEM_TYPE type;
    bool isBow = false;
    if (_id == Items::None)
    {
        return std::make_shared<Item>(Items::None, "Empty Slot", 0, 0, 0, 0, 0, 0, NONE);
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
        m_effects.emplace_back(effectType::EXTRA_DAMAGE, amountType::PERCENTAGE, 10, 0);
        m_price = 200;
        damage = 10;
        range = 1.5f;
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
        m_effects.emplace_back(effectType::EXTRA_DAMAGE, amountType::PERCENTAGE, 10, 0);
        m_price = 200;
        damage = 15;
        range = 2.0f;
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
        damage = 8;
        range = 1.0f;
    }
    else if (_id == Items::GreenStaff)
    {
        name = "Green Staff";
        type = STAFFWEAPON;
        textureTopPos = 0;
        textureLeftPos = 156;
        textureWidth = 20;
        textureHeight = 88;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::POISON, amountType::CONSTANT, 5, 3);
        m_price = 200;
        damage = 5;
        velocity = 1.0f;
    }
    else if (_id == Items::RedStaff)
    {
        name = "Red Staff";
        type = STAFFWEAPON;
        textureTopPos = 0;
        textureLeftPos = 200;
        textureWidth = 20;
        textureHeight = 88;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::LIFE_STEAL, amountType::PERCENTAGE, 10, 3);
        m_price = 200;
        damage = 5;
        velocity = 1.0f;
    }
    else if (_id == Items::AdvancedRedStaff)
    {
        name = "Advanced Red Staff";
        type = STAFFWEAPON;
        textureTopPos = 0;
        textureLeftPos = 252;
        textureWidth = 20;
        textureHeight = 88;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::LIFE_STEAL, amountType::PERCENTAGE, 20, 4);
        m_price = 300;
        damage = 10;
        velocity = 1.2f;
    }
    else if (_id == Items::AdvancedGreenStaff)
    {
        name = "Advanced Green Staff";
        type = STAFFWEAPON;
        textureTopPos = 0;
        textureLeftPos = 292;
        textureWidth = 20;
        textureHeight = 88;
        maxStackSize = 1;
        m_effects.emplace_back(effectType::POISON, amountType::CONSTANT, 10, 4);
        m_price = 300;
        damage = 10;
        velocity = 1.2f;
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
        damage = 12;
        range = 1.2f;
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
        m_effects.emplace_back(effectType::RESISTANCE, amountType::PERCENTAGE, 10, 0);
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
        m_effects.emplace_back(effectType::RESISTANCE, amountType::PERCENTAGE, 15, 0);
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
        m_effects.emplace_back(effectType::RESISTANCE, amountType::PERCENTAGE, 20, 0);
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
        m_effects.emplace_back(effectType::THORNS, amountType::PERCENTAGE, 10, 0);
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
        m_effects.emplace_back(effectType::THORNS, amountType::PERCENTAGE, 15, 0);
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
        m_effects.emplace_back(effectType::THORNS, amountType::PERCENTAGE, 20, 0);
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
        damage = 15;
        range = 1.5f;
    }
    else if (_id == Items::Bow)
    {
        isBow = true;
        name = "Bow";
        type = RANGEDWEAPON;
        normalBow = sf::IntRect(64, 312, 24, 52);
        chargedBow = sf::IntRect(304, 304, 52, 52);
        maxStackSize = 1;
        m_price = 100;
        damage = 10;
        velocity = 1.5f;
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
        damage = 12;
        range = 1.2f;
    }
    else if (_id == Items::Longbow)
    {
        isBow = true;
        name = "Longbow";
        type = RANGEDWEAPON;
        normalBow = sf::IntRect(64, 388, 24, 68);
        chargedBow = sf::IntRect(304, 384, 56, 68);
        maxStackSize = 1;
        m_price = 250;
        damage = 15;
        velocity = 2.0f;
    }
    else if (_id == Items::Crossbow)
    {
        isBow = true;
        name = "Crossbow";
        type = RANGEDWEAPON;
        normalBow = sf::IntRect(64, 488, 52, 48);
        chargedBow = sf::IntRect(320, 488, 52, 44);
        m_price = 250;
        damage = 20;
        velocity = 2.5f;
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
        textureTopPos = 153;
        textureLeftPos = 395;
        textureWidth = 44;
        textureHeight = 48;
        maxStackSize = 16;
        m_price = 8;
        duration = 10;
        m_effects.emplace_back(effectType::REGENERATION, amountType::CONSTANT, 10, duration);
    }
    else if (_id == Items::InstantHealPotion)
    {
        name = "Instant Heal Potion";
        type = POTION;
        textureTopPos = 153;
        textureLeftPos = 307;
        textureWidth = 44;
        textureHeight = 48;
        maxStackSize = 16;
        m_price = 12;
        duration = 0;
        m_effects.emplace_back(effectType::INSTANT_HEAL, amountType::CONSTANT, 40, duration);
    }
    else if (_id == Items::ManaRegenerationPotion)
    {
        name = "Mana Regeneration Potion";
        type = POTION;
        textureTopPos = 226;
        textureLeftPos = 306;
        textureWidth = 44;
        textureHeight = 48;
        maxStackSize = 16;
        m_price = 8;
        duration = 10;
        m_effects.emplace_back(effectType::MANA_REGENERATION, amountType::CONSTANT, 10, duration);
    }
    else if (_id == Items::LuckPotion)
    {
        name = "Luck Potion";
        type = POTION;
        textureTopPos = 226;
        textureLeftPos = 394;
        textureWidth = 45;
        textureHeight = 49;
        maxStackSize = 16;
        m_price = 42;
        duration = 30;
        m_effects.emplace_back(effectType::LUCK, amountType::PERCENTAGE, 20, duration);
    }


    if (type == MELEEWEAPON)
    {
        return std::make_shared<MeleeWeapon>(_id, name, maxStackSize, textureTopPos, textureLeftPos, textureWidth,
                                             textureHeight, m_price, damage, range);
    }
    if (type == RANGEDWEAPON)
    {
        if (isBow)
            return std::make_shared<RangedWeapons>(_id, name, maxStackSize, normalBow, chargedBow, m_price, damage,
                                                   velocity);

        return std::make_unique<RangedWeapons>(_id, name, maxStackSize, textureTopPos, textureLeftPos,
                                               textureWidth, textureHeight, m_price, damage, velocity);
    }
    if (type == STAFFWEAPON)
    {
        return std::make_shared<StaffWeapons>(_id, name, maxStackSize, textureTopPos, textureLeftPos, textureWidth,
                                              textureHeight, m_price, damage, velocity, m_effects);
    }
    if (type == POTION)
    {
        return std::make_shared<Potions>(_id, name, maxStackSize, textureTopPos, textureLeftPos, textureWidth,
                                         textureHeight, m_price, duration, m_effects);
    }
    //Use unspecified class for other item types
    return std::make_shared<Item>(_id, name, maxStackSize, textureTopPos, textureLeftPos, textureWidth, textureHeight,
                                  m_price, type);
}
