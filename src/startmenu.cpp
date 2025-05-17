// startmenu.cpp
// Implements a simple SFML-based start menu with hover and click feedback

#include "startmenu.h"
#include <SFML/Graphics.hpp>
#include <array>

namespace {
    constexpr unsigned int BUTTON_COUNT = 5; // Now: New Game, Load Game, Settings, Credits, Exit
    const std::array<std::string, BUTTON_COUNT> buttonLabels = {
        "New Game",
        "Load Game",
        "Settings",
        "Credits",
        "Exit"
    };
    const sf::Color normalColor   = sf::Color(70, 70, 70);
    const sf::Color hoverColor    = sf::Color(100, 100, 100);
    const sf::Color activeColor   = sf::Color(150, 150, 150);
    const float padding = 10.f;
}

StartMenu::StartMenu(sf::RenderWindow& window)
: m_window(window)
{
    // Load font
    if (!m_font.loadFromFile("assets/font/InterVariable.ttf")) {
        // handle error
    }

    // Load background texture
    if (!m_backgroundTexture.loadFromFile("assets/background.png")) {
        // handle error
    }
    m_backgroundSprite.setTexture(m_backgroundTexture);

    // Create buttons
    float buttonWidth = 200.f;
    float buttonHeight = 50.f;
    float startY = (m_window.getSize().y - (buttonHeight * BUTTON_COUNT + padding * (BUTTON_COUNT - 1))) / 2.f;
    float centerX = (m_window.getSize().x - buttonWidth) / 2.f;

    for (unsigned int i = 0; i < BUTTON_COUNT; ++i) {
        sf::RectangleShape btnShape;
        btnShape.setSize({buttonWidth, buttonHeight});
        btnShape.setFillColor(normalColor);
        btnShape.setPosition(centerX, startY + i * (buttonHeight + padding));
        m_buttons[i] = btnShape;

        sf::Text btnText;
        btnText.setFont(m_font);
        btnText.setString(buttonLabels[i]);
        btnText.setCharacterSize(24);
        btnText.setFillColor(sf::Color::White);
        // center text
        auto bounds = btnText.getLocalBounds();
        btnText.setPosition(
            centerX + (buttonWidth - bounds.width) / 2.f - bounds.left,
            startY + i * (buttonHeight + padding) + (buttonHeight - bounds.height) / 2.f - bounds.top
        );
        m_buttonTexts[i] = btnText;
    }
}

int StartMenu::run() {
    // Loop until window is closed or a button triggers exit
    while (m_window.isOpen()) {
        sf::Event event;
        while (m_window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                return -1; // Window closed by user
            }
            handleEvent(event);
        }

        update();

        // If a menu option was selected, return immediately
        if (m_shouldExit) {
            return m_choice;
        }

        m_window.clear();
        // Draw background and menu buttons
        m_window.draw(m_backgroundSprite);
        render();
        m_window.display();
    }
    return -1;
}

void StartMenu::handleEvent(const sf::Event& event) {
    if (event.type == sf::Event::MouseButtonPressed &&
        event.mouseButton.button == sf::Mouse::Left)
    {
        sf::Vector2f mousePos(sf::Mouse::getPosition(m_window));
        for (unsigned int i = 0; i < BUTTON_COUNT; ++i) {
            if (m_buttons[i].getGlobalBounds().contains(mousePos)) {
                m_activeIndex = i;
            }
        }
    }
}

void StartMenu::update() {
    sf::Vector2f mousePos(sf::Mouse::getPosition(m_window));
    for (unsigned int i = 0; i < BUTTON_COUNT; ++i) {
        // default state
        m_buttons[i].setFillColor(normalColor);
        // hover
        if (m_buttons[i].getGlobalBounds().contains(mousePos)) {
            m_buttons[i].setFillColor(hoverColor);
            // press state
            if (sf::Mouse::isButtonPressed(sf::Mouse::Left) && m_activeIndex == static_cast<int>(i)) {
                m_buttons[i].setFillColor(activeColor);
            }
        }
    }

    // check for click release
    if (sf::Mouse::isButtonPressed(sf::Mouse::Left) == false && m_activeIndex != -1) {
        int choice = m_activeIndex;
        m_activeIndex = -1;
        // return or signal choice
        m_choice = choice;
        m_shouldExit = true;
    }
}

void StartMenu::render() {
    for (unsigned int i = 0; i < BUTTON_COUNT; ++i) {
        m_window.draw(m_buttons[i]);
        m_window.draw(m_buttonTexts[i]);
    }
}

int StartMenu::getChoice() const {
    return m_choice;
}

bool StartMenu::shouldExit() const {
    return m_shouldExit;
}
