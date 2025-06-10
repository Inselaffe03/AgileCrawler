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

        ///
        /// @return true if player is near the npc
        bool hasCustomer() const;

        ///
        ///opens the GUI for the NPC
        void openGUI();

    protected:
        std::string m_name;
        bool m_hasCustomer = false;

        ///
        /// Imgui style for the NPC GUI
        void applyStyle();

        ///
        /// draws the GUI
        virtual void drawGUI();

        virtual std::string getWindowTitle() const;

        //* virtual drawMethods for deriving npc classes*//
        virtual void drawHeaderContent();

        virtual void drawMainContent();

        virtual void drawFooterContent();
    };
}


#endif //NEUTRALNPC_H
