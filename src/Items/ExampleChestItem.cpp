#include "ExampleChestItem.h"


ExampleChestItem::ExampleChestItem(const int _id, const std::string& _name) :
    Item(_id, _name, 16, "../../assets/moving-items.png", 170, 20, 130, 130)
{
}
