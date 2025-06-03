#ifndef MENU_H
#define MENU_H

#include <SFML/Graphics/RenderWindow.hpp>

/**
 * @brief Abstract base class for menus.
 */
class Menu
{
public:
    /**
     * @brief Constructs a Menu with a reference to the render window.
     *
     * @param window Reference to the SFML RenderWindow.
     * @param choice Optional initial menu choice. Defaults to 0.
     * @param shouldExit Optional initial value for whether the menu should exit. Defaults to false.
     */
    explicit Menu(sf::RenderWindow& window, const int choice = 0, const bool shouldExit = false)
        : m_window(window), m_shouldExit(shouldExit), m_choice(choice)
    {
    }

    virtual ~Menu() = default;

    /**
     * @brief Starts the menu loop and returns the user's selection.
     * @return Selection/status code of the menu.
     */
    virtual int run();

protected:
    sf::RenderWindow& m_window;     ///< Reference to the SFML window for rendering the menu.
    bool m_shouldExit;              ///< Indicates whether the menu loop should exit.
    int m_choice;                   ///< Stores the exit code.

    /**
     * @brief Renders the menu interface.
     */
    virtual void renderMenu() = 0;

    /**
     * @brief Processes window and input events.
     */
    virtual void processEvents();
};

#endif //MENU_H
