#ifndef POTIONS_H
#define POTIONS_H

#include "Item.h"

class Potions : public Item
{
public:

    Potions(Items _id, int _duration);

     explicit Potions(Items _id);

    const int duration { 0 }; // Duration of the potion effect in seconds
};


#endif
