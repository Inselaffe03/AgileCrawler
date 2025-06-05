//
// Created by pat on 6/3/25.
//

#include "itemNPC.h"
#include <vector>
#include <array>
#include <imgui.h>
#include "../../../entityHandler.h"

std::vector<std::array<std::string, 3> > getItemNamesAndDescriptionAndPrice();

Entity::itemNPC::itemNPC(const std::string& name)
    : neutralNPC(name), m_items { getItemNamesAndDescriptionAndPrice() }
{
}

void Entity::itemNPC::drawMainContent()
{
    int playerGold { 10 };
    int id { 1 };
    // Player stats info
    ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.8f, 1.0f), "Gold: %d", playerGold);
    ImGui::Separator();

    float content_width = ImGui::GetContentRegionAvail().x;
    float column_width = content_width / 2.0f - 5.0f;

    ImGui::Text("Items available");
    ImGui::Separator();

    for (auto& item: m_items)
    {
        ImGui::BeginGroup();
        ImGui::Text("%s", item[0].c_str());
        if (ImGui::IsItemHovered())
        {
            ImGui::BeginTooltip();
            ImGui::Text("%s", item[1].c_str());
            ImGui::EndTooltip();
        }

        ImGui::SameLine(column_width * 1.125f);
        ImGui::TextColored(ImVec4(1.0f, 0.7f, 0.0f, 1.0f), "Price: %s", item[2].c_str());

        ImGui::SameLine(content_width - 80);
        ImGui::PushID(id++);
        int itemPrice { 10 };
        bool canAfford = playerGold >= itemPrice;

        if (!canAfford)
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.3f, 0.3f, 0.3f, 0.6f));


        if (ImGui::Button("Buy", ImVec2(80, 0)) && canAfford)
        {
            std::cout << "bought " << item[0] << std::endl;
        }

        if (!canAfford)
            ImGui::PopStyleColor();

        ImGui::PopID();
        ImGui::EndGroup();

        if (id < m_items.size() - 1)
            ImGui::Separator();
    }
}

void Entity::itemNPC::drawFooterContent()
{
    neutralNPC::drawFooterContent();
}


void Entity::itemNPC::addItem(const Item& item)
{
}

std::vector<std::array<std::string, 3> > getItemNamesAndDescriptionAndPrice()
{
    std::vector<std::array<std::string, 3> > namesAndDescriptionAndPrice;
    std::array<std::string, 3> inserter;
    for (int i { 1 }; i < 28; ++i)
    {
        if (i == 8)
            continue;

        Item tmpItem {Item(static_cast<Items>(i))};
        inserter[0] = tmpItem.name;
        std::string additionalInfo { tmpItem.getDisplayEffects() + "\n" };
        inserter[1] = additionalInfo;
        inserter[2] = std::to_string(tmpItem.getPrice());

        namesAndDescriptionAndPrice.push_back(inserter);
    }

    return namesAndDescriptionAndPrice;
}
