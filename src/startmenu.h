//
// Created by User on 17.05.2025.
//

#ifndef STARTMENU_H
#define STARTMENU_H

#include <SFML/Graphics.hpp>
#include <array>

/**
 * @brief A simple start menu with four buttons:
 *        Load Game, Settings, Credits, Exit.
 *
 * Highlights on hover and click, and returns the index
 * of the chosen button when run() exits.
 */
class StartMenu {
public:
    /// Number of buttons in the menu
    static constexpr std::size_t BUTTON_COUNT = 4;

    /**
     * @param window  Reference to the SFML window where the menu will be drawn
     */
    explicit StartMenu(sf::RenderWindow& window);

    /**
     * @brief Runs the menu loop until the user makes a choice or closes the window.
     * @return Index of the button pressed (0 = Load Game, …, 3 = Exit), or -1 if window closed.
     */
    int run();

    /// @return The index of the button last selected
    int getChoice() const;

    /// @return True if the menu loop has ended due to a button click
    bool shouldExit() const;

private:
    /// Process SFML events (mouse clicks, window close)
    void handleEvent(const sf::Event& event);

    /// Update hover / pressed states and detect click‐release
    void update();

    /// Draw background + all buttons and their labels
    void render();

    sf::RenderWindow&                   m_window;           ///< Target window
    sf::Font                            m_font;             ///< Font for button labels
    sf::Texture                         m_backgroundTexture;///< Background image texture
    sf::Sprite                          m_backgroundSprite; ///< Background sprite

    std::array<sf::RectangleShape, BUTTON_COUNT> m_buttons;     ///< Button rectangles
    std::array<sf::Text,           BUTTON_COUNT> m_buttonTexts; ///< Button labels

    int  m_activeIndex  = -1; ///< Index of button currently pressed
    int  m_choice       = -1; ///< Index of button chosen on release
    bool m_shouldExit   = false; ///< Flag to break out of run()
};

#endif // STARTMENU_H
