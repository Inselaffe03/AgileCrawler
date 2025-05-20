//
// Created by chris on 15/05/2025.
//

#include "Room.h"
#include <stdexcept>
#include <vector>
#include "box2d/box2d.h"
#include "SFML/Graphics/RectangleShape.hpp"

Room::Room(b2WorldId myWorldId) : room_layout {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
  }, worldId {myWorldId}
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

Room::~Room() {
  unload();
}

void Room::render(sf::RenderWindow &window, int offsetX, int offsetY) {
  sf::RectangleShape debugBox;
  for (int y {0}; y < room_height; ++y) {
    for (int x {0}; x < room_width; ++x) {
      sf::Sprite* spriteToDraw {nullptr};

      if (room_layout[y][x] == 1) {
        spriteToDraw = &wall_sprite;
        if(showCollisionBox) {
          debugBox.setSize(sf::Vector2f(tile_size, tile_size));
          debugBox.setPosition(x * tile_size + offsetX, y * tile_size + offsetY);
          debugBox.setFillColor(sf::Color::Transparent);
          debugBox.setOutlineThickness(1.f);
          debugBox.setOutlineColor(sf::Color::Red);
          window.draw(debugBox);
        }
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

void Room::load(int offsetX, int offsetY) {
  float offsetXinMeter {offsetX / PPM};
  float offsetYinMeter {offsetY / PPM};

  for (int y {0}; y < room_height; y++) {
    for (int x {0}; x < room_width; x++) {
      if (room_layout[y][x] == 1) {
        b2BodyDef bodyDef {b2DefaultBodyDef()};
        bodyDef.type = b2_staticBody;

        float posX {(x + 0.5f) * (tile_size / PPM) + offsetXinMeter};
        float posY {(y + 0.5f) * (tile_size / PPM) + offsetYinMeter};
        bodyDef.position = (b2Vec2){ posX, posY };

        b2BodyId bodyId {b2CreateBody(worldId, &bodyDef)};

        b2Polygon boxShape;
        boxShape.vertices[0] = (b2Vec2){ -tile_size / 2.0f / PPM, -tile_size / 2.0f / PPM };
        boxShape.vertices[1] = (b2Vec2){  tile_size / 2.0f / PPM, -tile_size / 2.0f / PPM };
        boxShape.vertices[2] = (b2Vec2){  tile_size / 2.0f / PPM,  tile_size / 2.0f / PPM };
        boxShape.vertices[3] = (b2Vec2){ -tile_size / 2.0f / PPM,  tile_size / 2.0f / PPM };
        boxShape.count = 4;
        boxShape.radius = 0.01f;

        // 3. Shape def
        b2ShapeDef shapeDef {b2DefaultShapeDef()};
        shapeDef.material.friction = 0.3f;

        b2CreatePolygonShape(bodyId, &shapeDef, &boxShape);
        collisionBodies.push_back(bodyId);
      }
    }
  }
}

void Room::unload() {
  for (auto bodyId : collisionBodies) {
    if (b2Body_IsValid(bodyId)) {
      b2DestroyBody(bodyId);
    }
  }
  collisionBodies.clear();
}

bool Room::getIsRoomLoaded() {
  return isRoomLoaded;
}

void Room::setIsRoomLoaded(bool value) {
  isRoomLoaded = value;
}
