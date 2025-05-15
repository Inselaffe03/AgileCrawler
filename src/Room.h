//
// Created by chris on 15/05/2025.
//
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

#ifndef ROOM_H
#define ROOM_H



class Room {
private:
    int room_layout[11][11];
    sf::Texture wall_texture;
    sf::Sprite wall_sprite;
    sf::Texture floor_texture;
    sf::Sprite floor_sprite;
    sf::Texture door_texture;
    sf::Sprite door_sprite;
public:
    const int tile_size {32};
    const int room_width {11};
    const int room_height {11};
    Room();
    void render(sf::RenderWindow &window, int offsetX, int offsetY);
};



#endif //ROOM_H
