#include "ExampleEnemyItem.h"

ExampleEnemyItem::ExampleEnemyItem(const int _id, const std::string& _name) :
    Item(_id, _name, 16, "../../assets/moving-items.png", 150, 150, 130, 130)
{
}
