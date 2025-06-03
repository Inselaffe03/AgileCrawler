#include "PauseMenu.h"

#include "imgui-SFML.h"
#include "imgui.h"
#include "../Constants.h"
#include "SFML/Window/Event.hpp"

PauseMenu::PauseMenu(sf::RenderWindow& window) : Menu(window)
{
}

void PauseMenu::processEvents()
{
    sf::Event evt {};
    while (m_window.pollEvent(evt))
    {
        if (evt.type == sf::Event::KeyPressed || evt.type == sf::Event::KeyReleased)
        {
            if (evt.key.code >= 0 && evt.key.code < sf::Keyboard::KeyCount)
            {
                ImGui::SFML::ProcessEvent(evt);
            }
        }
        else
        {
            ImGui::SFML::ProcessEvent(evt);
        }

        if (evt.type == sf::Event::Closed)
        {
            m_window.close();
            m_choice = -1;
            m_shouldExit = true;
            return;
        }

        if (evt.type == sf::Event::KeyPressed && evt.key.code == sf::Keyboard::Escape)
        {
            m_shouldExit = true;
            m_choice = 1;
        }
    }
}

void PauseMenu::renderMenu()
{
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(WINDOW_WIDTH, WINDOW_HEIGHT));
    ImGui::Begin("PauseMenu", nullptr,
                 ImGuiWindowFlags_NoTitleBar |
                 ImGuiWindowFlags_NoResize |
                 ImGuiWindowFlags_NoMove |
                 ImGuiWindowFlags_NoScrollbar |
                 ImGuiWindowFlags_NoBackground);

    // Title
    ImGui::PushFont(ImGui::GetIO().Fonts->Fonts[0]);
    ImGui::SetWindowFontScale(2.5f);
    ImVec2 textSize = ImGui::CalcTextSize("Pause Menu");
    ImGui::SetWindowFontScale(1.0f);
    ImGui::PopFont();
    ImGui::SetCursorPos(ImVec2(
        (WINDOW_WIDTH - textSize.x) / 2,
        WINDOW_HEIGHT / 4
    ));
    ImGui::PushFont(ImGui::GetIO().Fonts->Fonts[0]);
    ImGui::SetWindowFontScale(2.5f);
    ImGui::Text("Pause Menu");
    ImGui::SetWindowFontScale(1.0f);
    ImGui::PopFont();

    constexpr float buttonWidth { 250 };
    constexpr float buttonHeight { 50 };
    constexpr float startY { WINDOW_HEIGHT * 0.4f };
    constexpr float spacing { 20 };
    const sf::Color normalColor { 70, 70, 70, 255 };
    const sf::Color hoverColor { 100, 100, 100, 255 };
    const sf::Color activeColor { 150, 150, 150, 255 };

    // Back to Game
    ImGui::SetCursorPos(ImVec2((WINDOW_WIDTH - buttonWidth) / 2, startY));
    ImGui::PushStyleColor(ImGuiCol_Button, normalColor);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, hoverColor);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, activeColor);
    if (ImGui::Button("Back to Game", ImVec2(buttonWidth, buttonHeight)))
    {
        m_choice = 1;
        m_shouldExit = true;
    }
    ImGui::PopStyleColor(3);

    // Settings
    ImGui::SetCursorPos(ImVec2((WINDOW_WIDTH - buttonWidth) / 2, startY + buttonHeight + spacing));
    ImGui::PushStyleColor(ImGuiCol_Button, normalColor);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, hoverColor);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, activeColor);
    if (ImGui::Button("Settings", ImVec2(buttonWidth, buttonHeight)))
    {
        m_choice = 2;
        m_shouldExit = true;
    }
    ImGui::PopStyleColor(3);

    // Quit to Main Menu
    ImGui::SetCursorPos(ImVec2((WINDOW_WIDTH - buttonWidth) / 2, startY + (buttonHeight + spacing) * 2));
    ImGui::PushStyleColor(ImGuiCol_Button, normalColor);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, hoverColor);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, activeColor);
    if (ImGui::Button("Quit to Main Menu", ImVec2(buttonWidth, buttonHeight)))
    {
        m_choice = 3;
        m_shouldExit = true;
    }
    ImGui::PopStyleColor(3);

    ImGui::End();
}
