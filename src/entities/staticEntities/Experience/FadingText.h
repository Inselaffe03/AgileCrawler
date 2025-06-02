//
// Created by patrik on 5/25/25.
//

#ifndef FADINGTEXT_H
#define FADINGTEXT_H

#include <string>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <iostream>

class FadingText
{
public:
    FadingText() = delete;

    FadingText(const std::string& text, const sf::Vector2f& position, const sf::Color& color = sf::Color::Yellow,
               float duration = 2.0f)
        : m_Duration { duration }
    {
        static sf::Font m_font;
        static bool fontLoaded { false };
        if (!fontLoaded)
        {
            if (!m_font.loadFromFile("../../assets/fonts/arial.ttf"))
            {
                std::cerr << "Error loading font" << std::endl;
            }
            fontLoaded = true;
        }

        m_Text.setFont(m_font);
        m_Text.setString(text);
        m_Text.setCharacterSize(20);
        m_Text.setFillColor(color);
        m_Text.setPosition(position);
        m_Velocity = sf::Vector2f(0.0f, -30.0f);
    }

    ///
    /// @param deltaTime
    /// @return true if the text should still be displayed, false if it should be removed
    bool update(float deltaTime);

    ///
    /// @param window
    /// draws the text
    void render(sf::RenderWindow& window);

private:
    sf::Text m_Text;
    float m_Duration;
    sf::Vector2f m_Velocity;
};


#endif //FADINGTEXT_H
