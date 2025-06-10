//
// Created by pat on 6/3/25.
//

#ifndef EXPERIENCENPC_H
#define EXPERIENCENPC_H
#include "neutralNPC.h"


namespace Entity
{
    class experienceNPC: public neutralNPC {
    public:
        experienceNPC() = delete;

        experienceNPC(std::string name):
        neutralNPC(name, "../../assets/Char_Barb_Sprite.png") {}

        void openShop() override;
    private:
    };
}


#endif //EXPERIENCENPC_H
