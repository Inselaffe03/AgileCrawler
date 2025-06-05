#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <vector>
#include "Effects.h"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/Sprite.hpp"
#include "SFML/Graphics/Texture.hpp"

enum ITEM_TYPE
{
    MELEEWEAPON,
    RANGEDWEAPON,
    SHIELD,
    AMMO,
    POTION,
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

class Item {
protected:
    // texture stuff
    std::string texturePath;
    int textureTopPos {}, textureLeftPos {}, textureWidth {}, textureHeight {};
    sf::Texture m_texture;
    sf::Sprite m_sprite;
    std::vector<Effects> m_effects;
    int m_price;



public:

    ITEM_TYPE type;

    virtual ~Item() = default;

    Items id { Items::None }; //Enum ID of the item
    std::string name;
    int maxStackSize { 64 }; //Max stack size of the item

    Item(Item const& _item);

    Item(Item&& _item) noexcept;

    explicit Item(Items items);

    void setAttributesById(Items _id);

    Item() = default; //id 0 = empty slot

    sf::Vector2f getPosition() const;

    void render(sf::RenderWindow& window, float posX, float posY);

    std::string getDisplayEffects() const;

    virtual std::string getAdditionalDisplayInfo(); //Displaying additional info such as damage, range, duration

    Item& operator=(Item const& _item);

    Item& operator=(Item&& _item) noexcept;

    int getPrice() const;
};

#endif
