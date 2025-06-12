#include "DeathMenu.h"

#include "imgui-SFML.h"
#include "imgui.h"
#include "SFML/Window/Event.hpp"
#include "../Settings/AudioManager.h"

DeathMenu::DeathMenu(sf::RenderWindow& window): Menu(window)
{
    AudioManager::getInstance().stopMusic();
    AudioManager::getInstance().playMusic("../../assets/sounds/music/deathmenu_music.ogg", false);
}

void DeathMenu::renderMenu()
{
    sf::Vector2u windowSize = m_window.getSize();

    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(static_cast<float>(windowSize.x), static_cast<float>(windowSize.y)));
    ImGui::Begin("GameOver", nullptr,
                 ImGuiWindowFlags_NoTitleBar |
                 ImGuiWindowFlags_NoResize |
                 ImGuiWindowFlags_NoMove |
                 ImGuiWindowFlags_NoScrollbar |
                 ImGuiWindowFlags_NoBackground);

    // Game Over
    ImGui::PushFont(ImGui::GetIO().Fonts->Fonts[0]);
    ImGui::SetWindowFontScale(3.0f);
    ImVec2 textSize = ImGui::CalcTextSize("GAME OVER");
    ImGui::SetWindowFontScale(1.0f);
    ImGui::PopFont();
    ImGui::SetCursorPos(ImVec2(
        (windowSize.x - textSize.x) / 2.f,
        windowSize.y / 3.f
    ));
    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 0, 0, 255));
    ImGui::PushFont(ImGui::GetIO().Fonts->Fonts[0]);
    ImGui::SetWindowFontScale(3.0f);
    ImGui::Text("GAME OVER");
    ImGui::SetWindowFontScale(1.0f);
    ImGui::PopFont();
    ImGui::PopStyleColor();

    constexpr float buttonWidth { 200.f };
    constexpr float buttonHeight { 40.f };
    constexpr float spacing { 20.f };

    ImGui::SetCursorPos(ImVec2(windowSize.x / 2.f - buttonWidth - spacing / 2.f, windowSize.y * 2.f / 3.f));
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.6f, 0.2f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.7f, 0.3f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.1f, 0.5f, 0.1f, 1.0f));
    if (ImGui::Button("Respawn", ImVec2(buttonWidth, buttonHeight)))
    {
        m_choice = 2;
        m_shouldExit = true;
    }
    ImGui::PopStyleColor(3);

    ImGui::SetCursorPos(ImVec2(windowSize.x / 2.f + spacing / 2.f, windowSize.y * 2.f / 3.f));
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.1f, 0.1f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.9f, 0.2f, 0.2f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.7f, 0.0f, 0.0f, 1.0f));
    if (ImGui::Button("Main Menu", ImVec2(buttonWidth, buttonHeight)))
    {
        m_choice = 1;
        m_shouldExit = true;
    }
    ImGui::PopStyleColor(3);

    ImGui::End();
}
