//
// Created by pat on 6/3/25.
//

#ifndef ITEMNPC_H
#define ITEMNPC_H
#include <string>

#include "neutralNPC.h"
#include "../../../Items/Item.h"


namespace Entity
{
    class itemNPC : public neutralNPC
    {
    private:
        std::vector<Item> m_inventory;

    protected:
        void drawMainContent() override;
        void drawFooterContent() override;

    public:
        itemNPC(const std::string& name);

        void addItem(const Item& item);
        void openShop() { openGUI(); }
    };
}


#endif //ITEMNPC_H
