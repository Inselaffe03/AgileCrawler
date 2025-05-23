#ifndef SETTINGSMENU_H
#define SETTINGSMENU_H

#include <SFML/Graphics/RenderWindow.hpp>
#include "Settings.h"

/**
 * @struct KeybindEntry
 * @brief Represents a single key binding entry for user actions.
 *
 * Contains the label for the action, a pointer to the integer key code, and an id for unique identification.
 */
struct KeybindEntry {
    const char* label;
    int* keyCode;
    int id;
};


/**
 * @class SettingsMenu
 * @brief Provides a menu interface for modifying user settings.
 *
 * The SettingsMenu class manages the display and interaction of the settings menu,
 * including key bindings and audio/difficulty settings.
 */
class SettingsMenu {
public:
    /**
     * @brief Constructs a SettingsMenu with the target render window.
     * 
     * @param window Reference to the SFML RenderWindow where the settings menu will be rendered.
     */
    explicit SettingsMenu(sf::RenderWindow& window);

    /**
     * @brief Runs the settings menu event loop.
     * 
     * Processes events and displays the menu until the user exits or closes the window.
     * @return User's action or selection (0 for "Save & Back", -1 for cancel/close).
     */
    int run();

private:
    sf::RenderWindow& m_window;  ///< Reference to the SFML window for rendering the menu.
    bool m_shouldExit;           ///< Indicates whether the menu loop should exit.
    int  m_choice;               ///< Stores the exit code.
    mutable int m_waitingForKey; ///< Temporarily stores the id of the key being rebound.
    Settings& settings;          ///< Reference to the global settings instance.
    std::vector<KeybindEntry> m_keybinds; ///< List of user-configurable key bindings.

    /**
     * @brief Renders the settings menu interface.
     */
    void renderMenu();

    /**
     * @brief Processes window and input events.
     */
    void processEvents();

    /**
     * @brief Checks if the given key code is already assigned to a different action.
     * 
     * @param keyCode Key code to check for duplicates.
     * @param excludeId Action ID to exclude from the check (usually the current binding).
     * @return True if the key is already assigned elsewhere, false otherwise.
     */
    bool isKeyAlreadyAssigned(int keyCode, int excludeId) const;
};

#endif //SETTINGSMENU_H
