//
// Created by pat on 6/3/25.
//

#ifndef ITEMNPC_H
#define ITEMNPC_H
#include <string>
#include <array>
#include <vector>
#include "neutralNPC.h"


namespace Entity
{
    class itemNPC : public neutralNPC
    {
    public:
        explicit itemNPC(const std::string& name);

    protected:
        void drawMainContent() override;

        void drawFooterContent() override;
    private:

        // [0] = item name, [1] = item description, [2] = item price
        std::vector<std::array<std::string, 3>> m_items;
    };
}


#endif //ITEMNPC_H
