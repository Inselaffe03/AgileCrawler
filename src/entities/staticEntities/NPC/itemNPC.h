//
// Created by pat on 6/3/25.
//

#ifndef ITEMNPC_H
#define ITEMNPC_H
#include <string>

#include "neutralNPC.h"


namespace Entity
{
    class itemNPC : public neutralNPC
    {
    public:
        itemNPC() = delete;
        itemNPC(std::string name):
        neutralNPC(name, "../../assets/Char_Barb_Sprite.png") {}

        void openShop() override;
    };
}


#endif //ITEMNPC_H
