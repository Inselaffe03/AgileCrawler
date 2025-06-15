#ifndef WEAPONS_H
#define WEAPONS_H

#include "Item.h"

class Weapons : public Item
{
public:
    Weapons(Items _id, std::string name, int maxStackSize, int textureTopPos, int textureLeftPos, int textureWidth,
            int textureHeight, int price, int damage, ITEM_TYPE type);

    int getDamage() const;
    virtual void doAttack();
    void setTopDownViewSprite(Items _id);

    int baseDamage { 0 }; // Damage dealt by the weapon
protected:
    std::string topDownTexturePath {};
    int topDownTopPos {}, topDownLeftPos {}, topDownWidth {}, topDownHeight {};
    sf::Texture topDownTexture;
    sf::Sprite topDownSprite;
};


#endif
