#include "Player.h"

#include "imgui-SFML.h"
#include "imgui.h"

using namespace Entity;

Player::Player(int _hp, int _hpMax, int _xp) : MovableEntity("../../assets/Char_Barb_Sprite.png", 0, 0, 128, 128, 1.5f),
                                               hp(_hp), hpMax(_hpMax), m_xpAmount(_xp)
{
    heartTexture.loadFromFile("../../assets/heart.png");
    font.loadFromFile("../../assets/fonts/arial.ttf");
}

void Player::damage(const int damage, std::vector<FadingText>& fadingTexts)
{
    hp -= damage;
    fadingTexts.emplace_back(
        std::to_string(damage),
        sf::Vector2f(getPosition().x * PPM, getPosition().y * PPM),
        sf::Color::Red
    );
}

void Player::render(sf::RenderWindow& window)
{
    MovableEntity::render(window);

    // Heart Icon
    sf::Sprite heartSprite;
    heartSprite.setTexture(heartTexture);
    heartSprite.setScale(0.5f, 0.5f);

    // HP Text
    sf::Text hpText;
    hpText.setFont(font);
    hpText.setCharacterSize(28);
    hpText.setFillColor(sf::Color::Red);
    hpText.setStyle(sf::Text::Bold);
    hpText.setString(std::to_string(hp) + "/" + std::to_string(hpMax));

    // Positioning
    constexpr float heartSpacing { 10.f };
    constexpr float marginLeft { WINDOW_WIDTH / 2 - 130 };
    constexpr float marginBottom { 67.f };

    constexpr float x { marginLeft };
    const float y { window.getSize().y - marginBottom - heartSprite.getGlobalBounds().height };

    heartSprite.setPosition(x, y);
    hpText.setPosition(x + heartSprite.getGlobalBounds().width + heartSpacing,
                       y + heartSprite.getGlobalBounds().height / 2.f - hpText.getLocalBounds().height);

    window.draw(heartSprite);
    window.draw(hpText);
}

int Player::renderDeathScreen(sf::RenderWindow& window)
{
    int returnCode { 0 };
    window.clear();

    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(WINDOW_WIDTH, WINDOW_HEIGHT));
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
        (WINDOW_WIDTH - textSize.x) / 2,
        WINDOW_HEIGHT / 3
    ));
    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 0, 0, 255));
    ImGui::PushFont(ImGui::GetIO().Fonts->Fonts[0]);
    ImGui::SetWindowFontScale(3.0f);
    ImGui::Text("GAME OVER");
    ImGui::SetWindowFontScale(1.0f);
    ImGui::PopFont();
    ImGui::PopStyleColor();

    // Buttons
    float buttonWidth { 200 };
    float buttonHeight { 40 };
    float spacing { 20 };

    // Respawn Button
    ImGui::SetCursorPos(ImVec2(WINDOW_WIDTH / 2 - buttonWidth - spacing / 2, WINDOW_HEIGHT * 2 / 3));
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.6f, 0.2f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.7f, 0.3f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.1f, 0.5f, 0.1f, 1.0f));

    if (ImGui::Button("Respawn", ImVec2(buttonWidth, buttonHeight)))
    {
        returnCode = 2;
    }

    ImGui::PopStyleColor(3);

    // Main menu Button
    ImGui::SetCursorPos(ImVec2(WINDOW_WIDTH / 2 + spacing / 2, WINDOW_HEIGHT * 2 / 3));
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.1f, 0.1f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.9f, 0.2f, 0.2f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.7f, 0.0f, 0.0f, 1.0f));

    if (ImGui::Button("Main Menu", ImVec2(buttonWidth, buttonHeight)))
        returnCode = 1;

    ImGui::PopStyleColor(3);


    ImGui::End();


    ImGui::SFML::Render(window);
    window.display();

    return returnCode;
}

int Player::getHp()
{
    return hp;
}

void Player::setHp(int _hp)
{
    hp = _hp;
}

int Player::getHpMax()
{
    return hpMax;
}

void Player::setHpMax(int _hpMax)
{
    hpMax = _hpMax;
}

void Player::addExp(int _exp)
{
    m_xpAmount += _exp;
}
