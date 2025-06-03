#ifndef DEATHMENU_H
#define DEATHMENU_H
#include "Menu.h"


class DeathMenu : public Menu
{
public:
    /**
     * @brief Constructs a DeathMenu with the target render window.
     *
     * @param window Reference to the SFML RenderWindow where the death menu will be rendered.
     */
    explicit DeathMenu(sf::RenderWindow& window);

private:
    /**
     * @brief Renders the settings menu interface.
     */
    void renderMenu() override;
};


#endif //DEATHMENU_H
