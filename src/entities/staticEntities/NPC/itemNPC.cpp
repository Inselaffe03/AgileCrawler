//
// Created by pat on 6/3/25.
//

#include "itemNPC.h"


Entity::itemNPC::itemNPC(const std::string &name)
    : neutralNPC(name)
{
}

void Entity::itemNPC::drawMainContent()
{
    neutralNPC::drawMainContent();
}

void Entity::itemNPC::drawFooterContent()
{
    neutralNPC::drawFooterContent();
}


void Entity::itemNPC::addItem(const Item &item)
{
}
