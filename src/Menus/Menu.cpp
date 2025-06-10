#include "Menu.h"

#include "imgui-SFML.h"
#include "SFML/Window/Event.hpp"

int Menu::run()
{
    sf::Clock deltaClock;
    while (m_window.isOpen() && !m_shouldExit)
    {
        processEvents();

        sf::Time deltaTime = deltaClock.restart();
        if (deltaTime.asSeconds() > 0.0f)
        {
            ImGui::SFML::Update(m_window, deltaTime);
            renderMenu();

            m_window.clear(sf::Color(30, 30, 30));
            ImGui::SFML::Render(m_window);
            m_window.display();
        }
    }
    return m_choice;
}

void Menu::processEvents()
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
    }
}
