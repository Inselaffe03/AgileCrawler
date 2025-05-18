#ifndef SETTINGSMENU_H
#define SETTINGSMENU_H

#include <SFML/Graphics/RenderWindow.hpp>
#include "Settings.h"

struct KeybindEntry {
    const char* label;
    int* keyCode;
    int id;
};


class SettingsMenu {
public:
    explicit SettingsMenu(sf::RenderWindow& window);
    int run();

private:
    sf::RenderWindow& m_window;
    bool m_shouldExit;
    int  m_choice;
    mutable int m_waitingForKey;
    Settings& settings;
    std::vector<KeybindEntry> m_keybinds;

    void renderMenu();
    void processEvents();
    bool isKeyAlreadyAssigned(int keyCode, int excludeId) const;
};

#endif //SETTINGSMENU_H
