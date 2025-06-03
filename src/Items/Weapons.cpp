#include "Weapons.h"
#include "Item.h"

Weapons::Weapons(const int _id, const int damage) : Item(_id), baseDamage(damage)
{
    setTopDownViewSprite(_id);
}

int Weapons::getDamage() const
{
    //Add effects here or later?
    return baseDamage;
}

void Weapons::setTopDownViewSprite(const int _id)
{
    if (_id == 1)
    {
        topDownLeftPos = 0;
        topDownTopPos = 292;
        topDownWidth = 20;
        topDownHeight = 88;
        topDownTexturePath = "../../assets/items_sprite.png";
        topDownTexture.loadFromFile(topDownTexturePath, sf::IntRect(topDownLeftPos, topDownTopPos, topDownWidth, topDownHeight));
        topDownTexture.setSmooth(true);
        topDownSprite.setTexture(topDownTexture);
        topDownSprite.setScale(.5f, .5f);
        topDownSprite.setOrigin(topDownSprite.getLocalBounds().width / 2.f, topDownSprite.getLocalBounds().height / 2.f);
    }
}
