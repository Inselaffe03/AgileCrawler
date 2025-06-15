//
// Created by pat on 6/3/25.
//

#include "itemNPC.h"
#include <vector>
#include <array>
#include <imgui.h>
#include "../../../entityHandler.h"
#include "../../../Settings/AudioManager.h"
#include "../../../Items/ItemFactory.h"

std::vector<std::array<std::string, 3> > getItemNamesAndDescriptionAndPrice();

Entity::itemNPC::itemNPC(const std::string& name)
    : neutralNPC(name), m_items { getItemNamesAndDescriptionAndPrice() }
{
}

void Entity::itemNPC::drawMainContent()
{
    AudioManager::getInstance().playSound("item_npc_greeting");

    int playerGold { entityHandler::getInstance().getPlayer()->getInventory().getGold() };
    int id { 1 };
    float discountFactor = 1.0f - 0.02f * entityHandler::getInstance().getPlayer()->getTraits()->at("Charisma");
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

        int itemPrice { static_cast<int>(stoi(item[2]) * discountFactor) };
        ImGui::SameLine(column_width * 1.125f);
        ImGui::TextColored(ImVec4(1.0f, 0.7f, 0.0f, 1.0f), "Price: %d", itemPrice);

        ImGui::SameLine(content_width - 80);
        ImGui::PushID(id++);

        bool canAfford = playerGold >= itemPrice;

        if (!canAfford)
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.3f, 0.3f, 0.3f, 0.6f));


        if (ImGui::Button("Buy", ImVec2(80, 0)) && canAfford)
        {

            auto inventorySpaceSameItem {entityHandler::getInstance().getPlayer()->getInventory().getSlotWithItem(static_cast<Items>(id - 1)) };
            auto inventorySpaceEmpty {entityHandler::getInstance().getPlayer()->getInventory().getEmptySlot() };

            if (inventorySpaceSameItem) {
                inventorySpaceSameItem->setAmount(inventorySpaceSameItem->getAmount() + 1);
                entityHandler::getInstance().getPlayer()->getInventory().addGold(-itemPrice);
            }
            else if (inventorySpaceEmpty)
            {
                const std::shared_ptr<Item> newItem { ItemFactory::createItem(static_cast<Items>(id - 1)) };
                inventorySpaceEmpty->setItem(newItem);
                inventorySpaceEmpty->setAmount(1);
                entityHandler::getInstance().getPlayer()->getInventory().addGold(-itemPrice);

                AudioManager::getInstance().playSound("item_npc_trade");
            }
            else
            {
                ImGui::OpenPopup("Inventory Full!");
            }
        }
        if (ImGui::BeginPopupModal("Inventory Full!", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
        {
            ImGui::Text("Your inventory is full!");
            if (ImGui::Button("OK", ImVec2(120, 0)))
            {
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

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

std::vector<std::array<std::string, 3> > getItemNamesAndDescriptionAndPrice()
{
    std::vector<std::array<std::string, 3> > namesAndDescriptionAndPrice;
    std::array<std::string, 3> inserter;
    for (int i { 1 }; i < 27; ++i)
    {
        auto tmpItem {ItemFactory::createItem(static_cast<Items>(i))};
        inserter[0] = tmpItem->name;
        std::string additionalInfo { tmpItem->getDisplayEffects() + "\n" };
        inserter[1] = additionalInfo;
        inserter[2] = std::to_string(tmpItem->getPrice());

        namesAndDescriptionAndPrice.push_back(inserter);
    }

    return namesAndDescriptionAndPrice;
}
