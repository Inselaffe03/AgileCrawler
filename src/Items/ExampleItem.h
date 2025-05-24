#ifndef EXAMPLEITEM_H
#define EXAMPLEITEM_H

#include <string>

#include "Item.h"

class ExampleItem : public Item
{
public:
    ExampleItem(const int _id, const std::string& _name);
};


#endif //EXAMPLEITEM_H
