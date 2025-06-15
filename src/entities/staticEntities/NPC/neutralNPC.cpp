//
// Created by pat on 6/3/25.
//
// neutralNPC.cpp
#include "neutralNPC.h"
#include <imgui.h>
#include "../../../entityHandler.h"

namespace Entity
{
    neutralNPC::neutralNPC(const std::string& name, std::string texturePath)
        : m_name { name }, StaticEntity(texturePath, 0, 0, 104, 48)
    {
    }

    void neutralNPC::openGUI()
    {
        if (hasCustomer())
        {
            applyStyle();
            drawGUI();
        }
    }

    void neutralNPC::applyStyle()
    {
        ImGuiStyle& style = ImGui::GetStyle();
        ImVec4 *colors = style.Colors;

        style.WindowBorderSize = 0.0f;
        style.ChildBorderSize = 1.0f;
        style.PopupBorderSize = 1.0f;

        ImVec4 base = ImVec4(0.184f, 0.184f, 0.184f, 1.0f);
        ImVec4 accent = ImVec4(0.498f, 0.651f, 0.961f, 1.0f);

        colors[ImGuiCol_WindowBg] = base;
        colors[ImGuiCol_ChildBg] = ImVec4(0.16f, 0.16f, 0.16f, 1.0f);
        colors[ImGuiCol_PopupBg] = ImVec4(0.14f, 0.14f, 0.14f, 1.0f);

        colors[ImGuiCol_Border] = ImVec4(0.22f, 0.22f, 0.22f, 1.0f);
        colors[ImGuiCol_BorderShadow] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);

        colors[ImGuiCol_Text] = ImVec4(0.92f, 0.92f, 0.92f, 1.0f);
        colors[ImGuiCol_TextDisabled] = ImVec4(0.6f, 0.6f, 0.6f, 1.0f);

        colors[ImGuiCol_FrameBg] = ImVec4(0.22f, 0.22f, 0.22f, 1.0f);
        colors[ImGuiCol_FrameBgHovered] = ImVec4(0.28f, 0.28f, 0.28f, 1.0f);
        colors[ImGuiCol_FrameBgActive] = accent;

        colors[ImGuiCol_CheckMark] = accent;

        colors[ImGuiCol_SliderGrab] = accent;
        colors[ImGuiCol_SliderGrabActive] = ImVec4(0.60f, 0.75f, 1.0f, 1.0f);

        colors[ImGuiCol_Button] = ImVec4(0.22f, 0.22f, 0.22f, 1.0f);
        colors[ImGuiCol_ButtonHovered] = ImVec4(0.27f, 0.27f, 0.27f, 1.0f);
        colors[ImGuiCol_ButtonActive] = accent;

        colors[ImGuiCol_Header] = ImVec4(0.22f, 0.22f, 0.22f, 1.0f);
        colors[ImGuiCol_HeaderHovered] = accent;
        colors[ImGuiCol_HeaderActive] = ImVec4(0.60f, 0.75f, 1.0f, 1.0f);

        colors[ImGuiCol_Separator] = ImVec4(0.28f, 0.28f, 0.28f, 1.0f);
        colors[ImGuiCol_SeparatorHovered] = accent;
        colors[ImGuiCol_SeparatorActive] = accent;

        colors[ImGuiCol_Tab] = ImVec4(0.22f, 0.22f, 0.22f, 1.0f);
        colors[ImGuiCol_TabHovered] = accent;
        colors[ImGuiCol_TabActive] = ImVec4(0.40f, 0.50f, 0.80f, 1.0f);
        colors[ImGuiCol_TabUnfocused] = base;
        colors[ImGuiCol_TabUnfocusedActive] = base;

        style.FrameRounding = 0.0f;
        style.GrabRounding = 0.0f;
        style.TabRounding = 0.0f;
        style.WindowRounding = 0.0f;
        style.PopupRounding = 0.0f;
        style.ScrollbarRounding = 0.0f;

        style.WindowBorderSize = 1.0f;
        style.FrameBorderSize = 1.0f;
    }

    std::string neutralNPC::getWindowTitle() const
    {
        return "Shop of " + m_name;
    }

    void neutralNPC::drawHeaderContent()
    {
        std::string title = getWindowTitle();
        float text_height = ImGui::GetTextLineHeight();

        ImGui::SetCursorPos(ImVec2(10, (30 - text_height) * 0.5f));
        ImGui::TextColored(ImVec4(0.8f, 0.8f, 1.0f, 1.0f), "%s", title.c_str());
    }

    void neutralNPC::drawMainContent()
    {
        ImGui::Text("Welcome to my shop!");
    }

    void neutralNPC::drawFooterContent()
    {
        ImGui::TextColored(ImVec4(0.9f, 0.4f, 0.4f, 1.0f), "Come back anytime!");
    }

    void neutralNPC::drawGUI()
    {
        ImGuiIO& io{ImGui::GetIO()};
        float scale{io.FontGlobalScale};
        ImGui::SetNextWindowSize(ImVec2(400*scale, 250*scale+100*scale), ImGuiCond_Always);
        if (!ImGui::Begin(getWindowTitle().c_str(), nullptr,
                     ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoDecoration))
        {
            return;
        }

        // Header section
        ImGui::BeginChild("ShopHeader", ImVec2(0, 30), false); {
            ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.08f, 0.08f, 0.08f, 1.0f));
            drawHeaderContent();
            ImGui::PopStyleColor();
        }
        ImGui::EndChild();

        // Shop content area
        ImGui::BeginChild("ShopContent", ImVec2(0, 0), true);
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.10f, 0.10f, 0.10f, 1.0f));

        float content_width = ImGui::GetContentRegionAvail().x;
        float content_height = ImGui::GetContentRegionAvail().y;

        // Main content section
        ImGui::BeginChild("MainContent", ImVec2(content_width, content_height * 0.85f), true);
        drawMainContent();
        ImGui::EndChild();

        // Footer section
        ImGui::BeginChild("Footer", ImVec2(content_width, 0), true);
        drawFooterContent();
        ImGui::EndChild();

        ImGui::PopStyleColor();
        ImGui::EndChild();
        ImGui::End();
    }

    bool neutralNPC::hasCustomer() const
    {
        const auto playerPos { entityHandler::getInstance().getPlayer()->getPosition() };
        const auto distance { b2Distance(this->getPosition(), playerPos) };
        return distance <= 3.0f;
    }
}
