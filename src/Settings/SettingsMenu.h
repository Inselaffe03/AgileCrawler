#ifndef SETTINGSMENU_H
#define SETTINGSMENU_H

#include <SFML/Graphics/RenderWindow.hpp>
#include "Settings.h"
#include "../Menus/Menu.h"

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
class SettingsMenu : public Menu {
public:
    /**
     * @brief Constructs a SettingsMenu with the target render window.
     *
     * @param window Reference to the SFML RenderWindow where the settings menu will be rendered.
     */
    explicit SettingsMenu(sf::RenderWindow& window);

private:
    mutable int m_waitingForKey; ///< Temporarily stores the id of the key being rebound.
    Settings& settings;          ///< Reference to the global settings instance.
    std::vector<KeybindEntry> m_keybinds; ///< List of user-configurable key bindings.

    /**
     * @brief Renders the settings menu interface.
     */
    void renderMenu() override;

    /**
     * @brief Processes window and input events.
     */
    void processEvents() override;

    /**
     * @brief Checks if the given key code is already assigned to a different action.
     * 
     * @param keyCode Key code to check for duplicates.
     * @param excludeId Action ID to exclude from the check (usually the current binding).
     * @return True if the key is already assigned elsewhere, false otherwise.
     */
    bool isKeyAlreadyAssigned(int keyCode, int excludeId) const;

    std::string m_previousMusicPath;
    bool m_wasMusicPlaying = false;
};

#endif //SETTINGSMENU_H
