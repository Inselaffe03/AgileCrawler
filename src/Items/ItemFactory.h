#ifndef ITEMFACTORY_H
#define ITEMFACTORY_H
#include "Item.h"


class ItemFactory
{
public:
    ItemFactory() = delete;

    static std::shared_ptr<Item>
    createItem(Items _id); //Item Factory. Automatically picks the correct item class and attributes by ID
};


#endif
