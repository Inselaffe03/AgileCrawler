#include "Weapons.h"
#include <iostream>
#include "Item.h"

Weapons::Weapons(const Items _id, const int damage) : Item(_id), baseDamage(damage)
{
    setTopDownViewSprite(_id);
}

int Weapons::getDamage() const
{
    //Add effects here or later?
    return baseDamage;
}

void Weapons::setTopDownViewSprite(const Items _id)
{
    if (_id == Items::AdvancedGreenStaff)
    {
        topDownLeftPos = 0;
        topDownTopPos = 292;
        topDownWidth = 20;
        topDownHeight = 88;
        topDownTexturePath = "../../assets/items_sprite.png";
        topDownTexture.loadFromFile(topDownTexturePath,
                                    sf::IntRect(topDownLeftPos, topDownTopPos, topDownWidth, topDownHeight));
        topDownTexture.setSmooth(true);
        topDownSprite.setTexture(topDownTexture);
        topDownSprite.setScale(.5f, .5f);
        topDownSprite.setOrigin(topDownSprite.getLocalBounds().width / 2.f,
                                topDownSprite.getLocalBounds().height / 2.f);
    }
    else
    {
        std::cerr << "Top Down View Sprite for Item ID " << static_cast<int>(_id) << " is not implemented yet." <<
                std::endl;
    }
}
