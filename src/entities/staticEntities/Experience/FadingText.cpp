//
// Created by patrik on 5/25/25.
//

#include "FadingText.h"
#include <SFML/Graphics/Color.hpp>
#include "SFML/Graphics/RenderWindow.hpp"

bool FadingText::update(float deltaTime)
{
    m_Duration -= deltaTime;
    if (m_Duration <= 0)
    {
        return false;
    }

    m_Text.move(m_Velocity * deltaTime);

    sf::Color color = m_Text.getFillColor();
    color.a = static_cast<sf::Uint8>(255 * (m_Duration / 2.0f));
    m_Text.setFillColor(color);

    return true;
}

void FadingText::render(sf::RenderWindow& window)
{
    window.draw(m_Text);
}
