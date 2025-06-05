//
// Created by pat on 6/3/25.
//

#ifndef NEUTRALNPC_H
#define NEUTRALNPC_H
#include "../StaticEntity.h"


namespace Entity
{
    class neutralNPC : public StaticEntity
    {
    public:
        explicit neutralNPC(const std::string& name, std::string texturePath = "../../assets/Char_Barb_Sprite.png");

        bool hasCustomer() const;

        void openGUI();

    protected:
        std::string m_name;
        bool m_hasCustomer = false;

        void applyStyle();

        virtual void drawGUI();

        virtual std::string getWindowTitle() const;

        virtual void drawHeaderContent();

        virtual void drawMainContent();

        virtual void drawFooterContent();
    };
}


#endif //NEUTRALNPC_H
