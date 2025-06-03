//
// Created by pat on 6/3/25.
//

#include "neutralNPC.h"

#include <imgui-SFML.h>
#include <iostream>

#include "SFML/Window/Event.hpp"
#include <imgui.h>

#include "../../../entityHandler.h"

void Entity::neutralNPC::openShop()
{
    if (hasCustomer())
    {
        std::string tmp { "Shop of " + m_name };
        ImGui::Begin(tmp.c_str());

        if (ImGui::Button("Buy"))
        {
            std::cout << "Buy" << std::endl;
        }

        ImGui::End();
    }
}

void Entity::neutralNPC::sell()
{
    std::cout << "sold" << std::endl;
}

bool Entity::neutralNPC::hasCustomer()
{
    auto target { entityHandler::getInstance().getPlayer()->getPosition() };
    const auto distance { b2Distance(this->getPosition(), target) };

    return distance <= 2.5;
}