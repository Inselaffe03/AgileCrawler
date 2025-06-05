#ifndef PAUSEMENU_H
#define PAUSEMENU_H
#include "Menu.h"


class PauseMenu : public Menu
{
public:
    /**
     * @brief Constructs a PauseMenu with the render window.
     *
     * @param window Reference to the SFML RenderWindow.
     */
    explicit PauseMenu(sf::RenderWindow& window);

private:
    /**
     * @brief Renders the pause menu.
     */
    void renderMenu() override;

    /**
     * @brief Processes window and input events.
     */
    void processEvents() override;
};


#endif //PAUSEMENU_H
