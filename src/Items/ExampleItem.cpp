#include "ExampleItem.h"

ExampleItem::ExampleItem(const int _id, const std::string& _name) :
    Item(_id, _name, 16, "../../assets/moving-items.png", 20, 20, 130, 130)
{
}
