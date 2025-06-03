#ifndef POTIONS_H
#define POTIONS_H

#include "Item.h"

class Potions : public Item
{
public:
    explicit Potions(int _id);

    Potions(int _id, int _duration);

    const int duration { 0 }; // Duration of the potion effect in seconds
};


#endif
