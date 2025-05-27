// startmenu.h
#ifndef STARTMENU_H
#define STARTMENU_H

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <array>

/**
 * @class StartMenu
 * @brief Displays an interactive start menu with multiple options.
 */
class StartMenu {
public:
    /**
     * @brief Constructs a StartMenu using the given window.
     * @param window SFML render window reference.
     */
    explicit StartMenu(sf::RenderWindow& window);

    /**
     * @brief Runs the menu loop until a selection occurs or window closes.
     * @return Index of chosen option, or -1 if closed.
     */
    int run();

    /**
     * @brief Retrieves the last choice made.
     * @return Button index selected.
     */
    int getChoice() const noexcept;

    /**
     * @brief Indicates if the menu has a choice and should exit.
     * @return True when a button was selected or window closed.
     */
    bool shouldExit() const noexcept;

private:
    sf::RenderWindow&              m_window;            ///< Reference to render window
    sf::Font                       m_font;              ///< Font for button texts
    sf::Texture                    m_backgroundTexture; ///< Background image texture
    sf::Sprite                     m_backgroundSprite;  ///< Background sprite
    std::array<sf::RectangleShape, 5> m_buttons;        ///< Button shapes
    std::array<sf::Text, 5>           m_buttonTexts;    ///< Button text labels

    int  m_activeIndex;   ///< Index of button currently pressed
    int  m_choice;        ///< Final chosen button index
    bool m_shouldExit;    ///< Flag to exit menu

    // Modular helper methods
    void loadAssets();      ///< Load font and background image
    void setupButtons();    ///< Initialize button shapes and labels
    void processEvents();   ///< Poll and handle SFML events
    void updateStates();    ///< Update hover and click state
    void renderMenu();      ///< Draw menu to window
private:
    void updateView();      ///< Resizes Elements and View
};

#endif // STARTMENU_H