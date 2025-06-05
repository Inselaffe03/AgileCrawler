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
        experienceNPC(const std::string& name);

        void openShop() { openGUI(); }

        void drawMainContent() override;
        void drawFooterContent() override;
    };
}


#endif //EXPERIENCENPC_H
