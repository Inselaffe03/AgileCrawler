//
// Created by chris on 15/05/2025.
//

#include "Room.h"
#include <stdexcept>

Room::Room() : room_layout {
    {1,1,1,1,1,2,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,1},
    {2,0,0,0,0,0,0,0,0,0,2},
    {1,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,2,1,1,1,1,1}
  }
{
  if(!wall_texture.loadFromFile("../../assets/temporary-wall.png"))
    throw std::runtime_error("Failed to load temporary-wall.png");

  if(!floor_texture.loadFromFile("../../assets/temporary-floor.png"))
    throw std::runtime_error("Failed to load temporary-floor.png");

  if(!door_texture.loadFromFile("../../assets/temporary-door.png"))
    throw std::runtime_error("Failed to load temporary-door.png");

  wall_sprite.setTexture(wall_texture);
  floor_sprite.setTexture(floor_texture);
  door_sprite.setTexture(door_texture);
}

void Room::render(sf::RenderWindow &window, int offsetX, int offsetY) {
  for (int y = 0; y < room_height; ++y) {
    for (int x = 0; x < room_width; ++x) {
      sf::Sprite* spriteToDraw = nullptr;

      if (room_layout[y][x] == 1) {
        spriteToDraw = &wall_sprite;
      } else if (room_layout[y][x] == 2) {
        spriteToDraw = &door_sprite;
      } else {
        spriteToDraw = &floor_sprite;
      }

      spriteToDraw->setPosition(x * tile_size + offsetX, y * tile_size + offsetY);
      window.draw(*spriteToDraw);
    }
  }
}