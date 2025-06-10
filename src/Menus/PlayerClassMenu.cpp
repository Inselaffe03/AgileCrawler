#include "PlayerClassMenu.h"

#include "imgui.h"
#include "SFML/Graphics/Sprite.hpp"

PlayerClassMenu::PlayerClassMenu(sf::RenderWindow& window): Menu(window)
{
    barbarTexture.loadFromFile("../../assets/sword.png");
    rangerTexture.loadFromFile("../../assets/arrow_Sprite.png");
}

void PlayerClassMenu::renderMenu()
{
    const sf::Vector2u windowSize = m_window.getSize();
    const auto windowWidth { static_cast<float>(windowSize.x) };
    const auto windowHeight { static_cast<float>(windowSize.y) };

    ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(windowWidth, windowHeight), ImGuiCond_Always);

    ImGui::Begin("ClassSelection",
                 nullptr,
                 ImGuiWindowFlags_NoTitleBar |
                 ImGuiWindowFlags_NoResize |
                 ImGuiWindowFlags_NoMove |
                 ImGuiWindowFlags_NoScrollbar
    );

    // Title
    ImGui::Spacing();
    ImGui::Spacing();
    ImGui::SetWindowFontScale(1.5f);
    const auto title { "Choose your Class" };
    const float titleWidth { ImGui::CalcTextSize(title).x };
    ImGui::SetCursorPosX((windowWidth - titleWidth) * 0.5f);
    ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.0f, 1.0f), "%s", title);
    ImGui::Spacing();
    ImGui::Spacing();
    ImGui::Spacing();
    ImGui::Separator();

    const float columnWidth { windowWidth * 0.44f };
    const float columnSpacing { windowWidth * 0.1f };
    const float columnHeight { windowHeight * 0.7f };

    ImGui::BeginChild("LeftColumn", ImVec2(columnWidth, columnHeight), false);

    const bool leftHovered { ImGui::IsWindowHovered() };
    if (leftHovered)
    {
        ImGui::GetWindowDrawList()->AddRect(
            ImGui::GetWindowPos(),
            ImVec2(ImGui::GetWindowPos().x + columnWidth, ImGui::GetWindowPos().y + columnHeight),
            IM_COL32(255, 255, 255, 255),
            0.0f, // Radius
            0, // Flags
            3.0f  // Thickness
        );
    }

    // Class Title
    ImGui::Spacing();
    ImGui::Spacing();
    float textWidth {ImGui::CalcTextSize("BARBAR").x};
    ImGui::SetCursorPosX((columnWidth - textWidth) * 0.5f);
    ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.0f, 1.0f), "BARBAR");
    ImGui::Spacing();
    ImGui::Spacing();

    // Barbar-Image
    const float barbarImageWidth {barbarTexture.getSize().x * 1.f};
    const float barbarImageHeight {barbarTexture.getSize().y * 1.f};
    ImGui::SetCursorPos(ImVec2(
        (columnWidth - barbarImageWidth) * 0.5f,
        (columnHeight - barbarImageHeight) * 0.5f
    ));
    ImGui::Image(barbarTexture.getNativeHandle(), ImVec2(barbarImageWidth, barbarImageHeight));

    if (leftHovered && ImGui::IsMouseClicked(0))
    {
        m_choice = 1;
        m_shouldExit = true;
    }

    ImGui::EndChild();

    ImGui::SameLine(0, columnSpacing);

    ImGui::BeginChild("RightColumn", ImVec2(columnWidth, columnHeight), false);

    const bool rightHovered = ImGui::IsWindowHovered();
    if (rightHovered)
    {
        ImGui::GetWindowDrawList()->AddRect(
            ImGui::GetWindowPos(),
            ImVec2(ImGui::GetWindowPos().x + columnWidth, ImGui::GetWindowPos().y + columnHeight),
            IM_COL32(255, 255, 255, 255),
            0.0f, // Radius
            0, // Flags
            3.0f  // Thickness
        );
    }

    // Class Title
    ImGui::Spacing();
    ImGui::Spacing();
    textWidth = ImGui::CalcTextSize("RANGER").x;
    ImGui::SetCursorPosX((columnWidth - textWidth) * 0.5f);
    ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.0f, 1.0f), "RANGER");
    ImGui::Spacing();
    ImGui::Spacing();

    // Ranger-Image
    const float rangerImageWidth {rangerTexture.getSize().x * 1.2f};
    const float rangerImageHeight {rangerTexture.getSize().y * 1.2f};
    ImGui::SetCursorPos(ImVec2(
        (columnWidth - rangerImageWidth) * 0.5f,
        (columnHeight - rangerImageHeight) * 0.5f
    ));
    ImGui::Image(rangerTexture.getNativeHandle(), ImVec2(rangerImageWidth, rangerImageHeight));

    if (rightHovered && ImGui::IsMouseClicked(0))
    {
        m_choice = 2;
        m_shouldExit = true;
    }

    ImGui::EndChild();

    // Back-Button
    constexpr float buttonWidth {130.0f};
    const float buttonY {ImGui::GetWindowPos().y + columnHeight + 20.0f};
    const sf::Color buttonColor { 70, 70, 70, 255 };

    ImGui::SetCursorPos(ImVec2((windowWidth - buttonWidth - 20) * 0.5f, buttonY + 50));
    ImGui::PushStyleColor(ImGuiCol_Button, buttonColor);
    if (ImGui::Button("Back To Main Menu", ImVec2(buttonWidth, 30.f)))
    {
        m_choice = 3;
        m_shouldExit = true;
    }
    ImGui::PopStyleColor(1);

    ImGui::End();
}
