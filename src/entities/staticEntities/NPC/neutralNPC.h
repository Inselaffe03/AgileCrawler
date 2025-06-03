//
// Created by pat on 6/3/25.
//

#ifndef NEUTRALNPC_H
#define NEUTRALNPC_H
#include "../StaticEntity.h"


namespace Entity
{
    class neutralNPC : public StaticEntity{
    public:
        neutralNPC() = delete;

        neutralNPC(std::string name, std::string assetPath):
        m_name {name}, StaticEntity( assetPath, 0, 0,128,128){}

       virtual void openShop() = 0;

    protected:
        void sell();
        bool hasCustomer();
        const std::string m_name;
    };
}


#endif //NEUTRALNPC_H
