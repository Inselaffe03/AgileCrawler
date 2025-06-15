#include "Weapons.h"
#include <utility>
#include "Item.h"

Weapons::Weapons(const Items _id, std::string name, const int maxStackSize, const int textureTopPos,
                 const int textureLeftPos, const int textureWidth, const int textureHeight, const int price,
                 const int damage, ITEM_TYPE type) : Item(_id, std::move(name), maxStackSize, textureTopPos, textureLeftPos,
                                          textureWidth, textureHeight, price, type), baseDamage(damage)
{
    setTopDownViewSprite(_id);
}

int Weapons::getDamage() const
{
    //Add effects here or later?
    return baseDamage;
}

void Weapons::doAttack()
{
}

void Weapons::setTopDownViewSprite(const Items _id)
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
