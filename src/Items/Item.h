#ifndef ITEM_H
#define ITEM_H

#include <memory>
#include <string>
#include <vector>
#include "Effects.h"
#include "box2d/math_functions.h"
#include "box2d/types.h"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/Sprite.hpp"
#include "SFML/Graphics/Texture.hpp"

enum ITEM_TYPE
{
    MELEEWEAPON,
    RANGEDWEAPON,
    STAFFWEAPON,
    SHIELD,
    AMMO,
    POTION,
    NONE
};


enum class Items
{
    None = 0,
    BroadSword,
    GreatAxe,
    HandAxe,
    GreenStaff,
    RedStaff,
    AdvancedRedStaff,
    AdvancedGreenStaff,
    Gladius,
    RoundWoodenShield,
    OvalWoodenShield,
    SquareWoodenShield,
    BusterSword,
    RoundMetalShield,
    OvalMetalShield,
    SquareMetalShield,
    Ninjato,
    Bow,
    Arrow,
    Rapier,
    Longbow,
    Crossbow,
    CrossbowBolt,
    RegenerationPotion,
    InstantHealPotion,
    ManaRegenerationPotion,
    LuckPotion,
};

class Item
{
protected:
    // texture stuff
    std::string texturePath { "../../assets/items_sprite.png" }; // Path to the texture file
    int textureTopPos, textureLeftPos, textureWidth, textureHeight;
    sf::Texture m_texture;
    sf::Sprite m_sprite;
    std::vector<Effects> m_effects;
    int m_price;

public:
    ITEM_TYPE type {};


    virtual ~Item() = default;

    Items id { Items::None }; //Enum ID of the item
    std::string name;
    int maxStackSize { 64 }; //Max stack size of the item
    b2RevoluteJointDef m_jointToOwner;
    b2BodyId m_bodyId;

    Item() = delete; //id 0 = empty slot

    Item(Items _id, std::string _name, int _maxStackSize, int _textureTopPos, int _textureLeftPos, int _textureWidth,
         int _textureHeight, int _price, ITEM_TYPE type);

    sf::Vector2f getPosition() const;

    void update(b2Rot playerBodyRotation, b2Vec2 playerPosition) const;

    void render(sf::RenderWindow& window, float posX, float posY);

    std::string getDisplayEffects() const;

    virtual std::string getAdditionalDisplayInfo(); //Displaying additional info such as damage, range, duration

    int getPrice() const;

    const std::string& getTexturePath() const;

    int getTextureTopPos() const;

    int getTextureLeftPos() const;

    int getTextureWidth() const;

    int getTextureHeight() const;
};

#endif
