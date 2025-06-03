// startmenu.cpp
// Implements an SFML-based start menu with hover, active, and click states.

#include "startmenu.h"
#include <SFML/Graphics.hpp>
#include <array>
#include <iostream>

namespace {
    constexpr std::size_t c_ButtonCount = 5; ///< Number of menu options.
    const std::array<std::string, c_ButtonCount> c_ButtonLabels = {
        "New Game",
        "Load Game",
        "Settings",
        "Credits",
        "Exit"
    };
    const sf::Color c_NormalColor = {70, 70, 70, 255};    ///< Default button color.
    const sf::Color c_HoverColor  = {100, 100, 100, 255}; ///< Mouse over color.
    const sf::Color c_ActiveColor = {150, 150, 150, 255}; ///< Mouse pressed color.
    constexpr float   c_Padding     = 10.f;                                   ///< Space between buttons.
}

StartMenu::StartMenu(sf::RenderWindow& window) : m_window(window), m_activeIndex(-1), m_choice(-1), m_shouldExit(false) {
    loadAssets();
    setupButtons();
    updateView();
}

int StartMenu::run() {
    while (m_window.isOpen()) {
        processEvents();
        updateStates();
        if (m_shouldExit) return m_choice;
        renderMenu();
    }
    return -1;
}

int StartMenu::getChoice() const noexcept {
    return m_choice;
}

bool StartMenu::shouldExit() const noexcept {
    return m_shouldExit;
}

void StartMenu::loadAssets() {
    if (!m_font.loadFromFile("../../assets/font/InterVariable.ttf")) {
        // TODO: handle font load failure
    }
    if (!m_backgroundTexture.loadFromFile("../../assets/background.png")) {
        // TODO: handle texture load failure
    }
    m_backgroundSprite.setTexture(m_backgroundTexture);
}

void StartMenu::setupButtons() {
    const float btnW = 200.f;
    const float btnH = 50.f;
    const float totalH = btnH * static_cast<float>(c_ButtonCount)
                         + c_Padding * static_cast<float>(c_ButtonCount - 1);
    const float startY = (static_cast<float>(m_window.getSize().y) - totalH) * 0.5f;
    const float centerX = (static_cast<float>(m_window.getSize().x) - btnW) * 0.5f;

    for (std::size_t i = 0; i < c_ButtonCount; ++i) {
        m_buttons[i].setSize({btnW, btnH});
        m_buttons[i].setFillColor(c_NormalColor);
        m_buttons[i].setPosition(
            centerX,
            startY + static_cast<float>(i) * (btnH + c_Padding)
        );

        m_buttonTexts[i].setFont(m_font);
        m_buttonTexts[i].setString(c_ButtonLabels[i]);
        m_buttonTexts[i].setCharacterSize(24);
        m_buttonTexts[i].setFillColor(sf::Color::White);

        const auto bounds = m_buttonTexts[i].getLocalBounds();
        m_buttonTexts[i].setPosition(
            centerX + (btnW - bounds.width) * 0.5f - bounds.left,
            startY
            + static_cast<float>(i) * (btnH + c_Padding)
            + (btnH - bounds.height) * 0.5f
            - bounds.top
        );
    }
}

void StartMenu::updateView(){
    sf::FloatRect visibleArea(0, 0, m_window.getSize().x, m_window.getSize().y);
    m_window.setView(sf::View(visibleArea));
    float targetWidth = m_window.getSize().x * 0.75f;
    float targetHeight = m_window.getSize().y;
    sf::Vector2u textureSize = m_backgroundSprite.getTexture()->getSize();
    float scaleX = targetWidth / textureSize.x;
    float scaleY = targetHeight / textureSize.y;
    m_backgroundSprite.setScale(scaleX, scaleY);
    m_backgroundSprite.setPosition(0.f, 0.f);
}

void StartMenu::processEvents() {
    sf::Event evt{};
    while (m_window.pollEvent(evt)) {
        if (evt.type == sf::Event::Closed) {
            m_window.close();
            m_choice = -1;
            m_shouldExit = true;
            return;
        }
        if (evt.type == sf::Event::MouseButtonPressed && evt.mouseButton.button == sf::Mouse::Left) {
            const sf::Vector2f mp = sf::Vector2f(
                static_cast<float>(evt.mouseButton.x),
                static_cast<float>(evt.mouseButton.y)
            );
            for (std::size_t i = 0; i < c_ButtonCount; ++i) {
                if (m_buttons[i].getGlobalBounds().contains(mp)) {
                    m_activeIndex = static_cast<int>(i);
                    break;
                }
            }
        }
        if (evt.type == sf::Event::Resized){
            sf::FloatRect visibleArea(0, 0, evt.size.width, evt.size.height);
            m_window.setView(sf::View(visibleArea));

        }
        if (evt.type == sf::Event::Resized) {
            loadAssets();
            setupButtons();
            updateView();
        }
    }
}

void StartMenu::updateStates() {
    const sf::Vector2f mp = sf::Vector2f(
        static_cast<float>(sf::Mouse::getPosition(m_window).x),
        static_cast<float>(sf::Mouse::getPosition(m_window).y)
    );
    for (std::size_t i = 0; i < c_ButtonCount; ++i) {
        m_buttons[i].setFillColor(c_NormalColor);
        if (m_buttons[i].getGlobalBounds().contains(mp)) {
            m_buttons[i].setFillColor(c_HoverColor);
            if (m_activeIndex == static_cast<int>(i) && sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
                m_buttons[i].setFillColor(c_ActiveColor);
            }
        }
    }
    if (!sf::Mouse::isButtonPressed(sf::Mouse::Left) && m_activeIndex >= 0) {
        m_choice = m_activeIndex;
        m_activeIndex = -1;
        m_shouldExit = true;
    }
}

void StartMenu::renderMenu()
{
    m_window.clear();
    m_window.draw(m_backgroundSprite);
    for (std::size_t i = 0; i < c_ButtonCount; ++i) {
        m_window.draw(m_buttons[i]);
        m_window.draw(m_buttonTexts[i]);
    }
    m_window.display();
}

