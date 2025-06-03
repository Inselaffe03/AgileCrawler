//
// Created by pat on 6/3/25.
//

#include "experienceNPC.h"
#include <imgui.h>
#include <array>
#include <iostream>

#include "../../../entityHandler.h"

void Entity::experienceNPC::openShop()
{
    if (hasCustomer())
    {
        std::string tmp { "Shop of " + m_name };
        ImGui::Begin(tmp.c_str());

        std::array<std::string, 4> options { "Strength", "Dexterity", "Vigor", "Charisma" };
        auto playerTraits { entityHandler::getInstance().getPlayer()->getTraits()};
        std::string tmp2 { "Required Experience: " + std::to_string(entityHandler::getInstance().getPlayer()->getLevel() * 10)};
        ImGui::Text("%s", tmp2.c_str());

        for (int i { 0 }; i < options.size(); ++i)
        {
            ImGui::Text("%s", options[i].c_str());
            ImGui::SameLine();
            if (ImGui::Button(("Buy##" + std::to_string(i)).c_str()))
            {
                entityHandler::getInstance().getPlayer()->increaseTraits(options[i]);
            }
            ImGui::SameLine();

            int playerTrait {playerTraits.at(options[i])};

            ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "%d", playerTrait);
        }
        ImGui::End();
    }
}
