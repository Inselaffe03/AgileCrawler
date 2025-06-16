#ifndef PLAYERCLASSMENU_H
#define PLAYERCLASSMENU_H
#include "Menu.h"
#include "SFML/Graphics/Texture.hpp"


enum PlayerClass
{
    BARBAR,
    RANGER,
    MAGE
};

class PlayerClassMenu final : public Menu
{
public:
    /**
     * @brief Constructs a DeathMenu with the target render window.
     *
     * @param window Reference to the SFML RenderWindow where the death menu will be rendered.
     */
    explicit PlayerClassMenu(sf::RenderWindow& window);

private:
    /**
     * @brief Renders the player class selection menu interface.
     */
    void renderMenu() override;

    sf::Texture barbarTexture;
    sf::Texture rangerTexture;
    sf::Texture mageTexture;
};


#endif //PLAYERCLASSMENU_H
