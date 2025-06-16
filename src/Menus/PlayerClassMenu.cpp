#include "PlayerClassMenu.h"

#include "imgui.h"
#include "SFML/Graphics/Sprite.hpp"

PlayerClassMenu::PlayerClassMenu(sf::RenderWindow& window): Menu(window)
{
    barbarTexture.loadFromFile("../../assets/sword.png");
    rangerTexture.loadFromFile("../../assets/Arrow_Sprite.png");
    mageTexture.loadFromFile("../../assets/Poision_Projectile.png");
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

    const float columnSpacing { windowWidth * 0.02f };
    const float columnWidth { (windowWidth - 2 * columnSpacing) / 3.02f };
    const float columnHeight { windowHeight * 0.7f };

    auto drawClassColumn = [&](const std::string& id, const std::string& label, const sf::Texture& texture,
                               const int choiceValue)
    {
        ImGui::BeginChild(id.c_str(), ImVec2(columnWidth, columnHeight), false);
        const bool hovered = ImGui::IsWindowHovered();
        if (hovered)
        {
            ImGui::GetWindowDrawList()->AddRect(
                ImGui::GetWindowPos(),
                ImVec2(ImGui::GetWindowPos().x + columnWidth, ImGui::GetWindowPos().y + columnHeight),
                IM_COL32(255, 255, 255, 255),
                0.0f, 0, 3.0f
            );
        }

        ImGui::Spacing();
        ImGui::Spacing();
        const float textWidth { ImGui::CalcTextSize(label.c_str()).x };
        ImGui::SetCursorPosX((columnWidth - textWidth) * 0.5f);
        ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.0f, 1.0f), "%s", label.c_str());
        ImGui::Spacing();
        ImGui::Spacing();

        constexpr float scale = 1.2f;
        const float imageWidth = texture.getSize().x * scale;
        const float imageHeight = texture.getSize().y * scale;
        ImGui::SetCursorPos(ImVec2(
            (columnWidth - imageWidth) * 0.5f,
            (columnHeight - imageHeight) * 0.5f
        ));
        ImGui::Image(texture.getNativeHandle(), ImVec2(imageWidth, imageHeight));

        if (hovered && ImGui::IsMouseClicked(0))
        {
            m_choice = choiceValue;
            m_shouldExit = true;
        }

        ImGui::EndChild();
    };

    drawClassColumn("BarbarColumn", "BARBAR", barbarTexture, 1);
    ImGui::SameLine(0, columnSpacing);
    drawClassColumn("RangerColumn", "RANGER", rangerTexture, 2);
    ImGui::SameLine(0, columnSpacing);
    drawClassColumn("MageColumn", "MAGE", mageTexture, 3);

    // Back-Button
    constexpr float buttonWidth { 140.0f };
    const float buttonY { ImGui::GetWindowPos().y + columnHeight + 20.0f };
    const sf::Color buttonColor { 70, 70, 70, 255 };

    ImGui::SetCursorPos(ImVec2((windowWidth - buttonWidth - 20) * 0.5f, buttonY + 50));
    ImGui::PushStyleColor(ImGuiCol_Button, buttonColor);
    if (ImGui::Button("Back To Menu", ImVec2(buttonWidth, 30.f)))
    {
        m_choice = 4;
        m_shouldExit = true;
    }
    ImGui::PopStyleColor(1);

    ImGui::End();
}
