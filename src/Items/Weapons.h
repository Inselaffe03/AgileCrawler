#ifndef POTIONS_H
#define POTIONS_H

#include "Item.h"

class Weapons : public Item
{
public:
    Weapons(Items _id, int damage);

    int getDamage() const;

    void setTopDownViewSprite(Items _id);

    int baseDamage { 0 }; // Damage dealt by the weapon
protected:
    std::string topDownTexturePath {};
    int topDownTopPos {}, topDownLeftPos {}, topDownWidth {}, topDownHeight {};
    sf::Texture topDownTexture;
    sf::Sprite topDownSprite;
};


#endif
