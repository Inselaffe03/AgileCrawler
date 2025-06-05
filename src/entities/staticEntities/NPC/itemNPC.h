//
// Created by pat on 6/3/25.
//

#ifndef ITEMNPC_H
#define ITEMNPC_H
#include <string>
#include <array>
#include <vector>
#include "neutralNPC.h"
#include "../../../Items/Item.h"


namespace Entity
{
    class itemNPC : public neutralNPC
    {
    public:
        explicit itemNPC(const std::string& name);

        void addItem(const Item& item);

    protected:
        void drawMainContent() override;

        void drawFooterContent() override;
    private:
        std::vector<std::array<std::string, 3>> m_items;
    };
}


#endif //ITEMNPC_H
