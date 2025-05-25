//
// Created by pat on 5/20/25.
//

#include "Experience.h"
using namespace Entity;
void Experience::getExp(Player& player)
{
    //check if the player hits the experience
    if (b2Distance(getPosition(), player.getPosition()) == 0)
    {
//        player.addExp(m_xpAmount);
        this->Despawn();
    }
}