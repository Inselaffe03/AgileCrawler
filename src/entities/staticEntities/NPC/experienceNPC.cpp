//
// Created by pat on 6/3/25.
//

#include "experienceNPC.h"
#include <imgui.h>
#include <array>
#include "../../../entityHandler.h"
#include "../../../Settings/AudioManager.h"

namespace Entity
{
    experienceNPC::experienceNPC(const std::string& name) : neutralNPC(name)
    {
    }

    void experienceNPC::drawMainContent()
    {
        AudioManager::getInstance().playSound("experience_npc_greeting");

        auto player = entityHandler::getInstance().getPlayer();
        auto playerTraits = player->getTraits();
        float discountFactor = 1.0f - 0.02f * entityHandler::getInstance().getPlayer()->getTraits()->at("Charisma");
        int requiredExp = (player->getLevel() * 10) * discountFactor;
        int currentExp = player->getExp();

        // Player stats info
        ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.8f, 1.0f), "Player Level: %d", player->getLevel());
        ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.8f, 1.0f), "Experience: %d / %d", currentExp, requiredExp);
        ImGui::Separator();

        float content_width = ImGui::GetContentRegionAvail().x;
        float column_width = content_width / 2.0f - 5.0f;

        ImGui::Text("Character Traits");
        ImGui::Separator();

        std::array<std::string, 4> options { "Strength", "Dexterity", "Vigor", "Charisma" };
        std::array<std::string, 4> traitDescriptions {
        "Erhöht die Angriffskraft.",
        "Verbessert die Beweglichkeit",
        "Erhalte mehr Lebenspunkte.",
        "Werde charismatischer, um bessere Preise zu erhalten."
        };

        for (int i = 0; i < options.size(); ++i)
        {
            ImGui::BeginGroup();
            ImGui::Text("%s", options[i].c_str());
            if (ImGui::IsItemHovered())
            {
                ImGui::BeginTooltip();
                ImGui::Text("%s", traitDescriptions[i].c_str());
                ImGui::EndTooltip();
            }
            int playerTrait = playerTraits->at(options[i]);
            ImGui::SameLine(column_width * 0.5f);
            ImGui::TextColored(ImVec4(1.0f, 0.7f, 0.0f, 1.0f), "Level: %d", playerTrait);

            ImGui::SameLine(content_width - 80);
            ImGui::PushID(i);
            bool canAfford = currentExp >= requiredExp;

            if (!canAfford)
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.3f, 0.3f, 0.3f, 0.6f));

            if (ImGui::Button("Upgrade", ImVec2(80, 0)) && canAfford)
            {
                player->increaseTraits(options[i], requiredExp);
                AudioManager::getInstance().playSound("experience_npc_trade");
            }

            if (!canAfford)
                ImGui::PopStyleColor();

            ImGui::PopID();
            ImGui::EndGroup();

            if (i < options.size() - 1)
                ImGui::Separator();
        }
    }

    void experienceNPC::drawFooterContent()
    {
        float discountFactor = 1.0f - 0.02f * entityHandler::getInstance().getPlayer()->getTraits()->at("Charisma");
        int requiredExp = entityHandler::getInstance().getPlayer()->getLevel() * 10 * discountFactor;
        ImGui::TextColored(ImVec4(0.9f, 0.4f, 0.4f, 1.0f),
                           "Each upgrade costs %d experience points", requiredExp);
    }
}
