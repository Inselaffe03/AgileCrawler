//
// Created by findus on 02.06.25.
//

#ifndef EXAMPLECHESTITEM_H
#define EXAMPLECHESTITEM_H
#include <string>
#include "Item.h"

class ExampleChestItem : public Item
{
public:
    ExampleChestItem(const int _id, const std::string& _name);
};


#endif //EXAMPLECHESTITEM_H
