//Room.cpp

/*includes*/
//c++
#include <stdexcept>
#include <vector>
#include <sstream>
#include <iomanip>
#include <fstream>
#include <iostream>

//SFML
#include "SFML/Graphics/RectangleShape.hpp"

//custom
#include "Room.h"

Room::Room(b2WorldId myWorldId) : room_layout {
  /* Meaning of different numbers:
   * 0 = floor
   * 1 = wall
   * 2 = door
   * 3 = rock
   * Still load the floor tile but could be used for spawn locations later:
   * 4 = enemy spawn
   * 5 = chest spawn
   * 6 = trader spawn
   * 7 = trainer spawn
   * 8 = player spawn
   */
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {2,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
}, worldId {myWorldId}
{
  if(!wall_texture.loadFromFile("../../assets/temporary-wall.png"))
    throw std::runtime_error("Failed to load temporary-wall.png");

  if(!floor_texture.loadFromFile("../../assets/temporary-floor.png"))
    throw std::runtime_error("Failed to load temporary-floor.png");

  if(!door_texture.loadFromFile("../../assets/temporary-door.png"))
    throw std::runtime_error("Failed to load temporary-door.png");

  if(!rock_texture.loadFromFile("../../assets/temporary-rock.png"))
    throw std::runtime_error("Failed to load temporary-rock.png");

  wall_sprite.setTexture(wall_texture);
  floor_sprite.setTexture(floor_texture);
  door_sprite.setTexture(door_texture);
  rock_sprite.setTexture(rock_texture);
}

Room::Room(b2WorldId myWorldId, int layout[ROOM_HEIGHT][ROOM_WIDTH]) : worldId {myWorldId} {
  for (int y {0}; y < room_height; y++) {
    for (int x {0}; x < room_width; x++) {
      room_layout[y][x] = layout[y][x];
    }
  }
  if(!wall_texture.loadFromFile("../../assets/temporary-wall.png"))
    throw std::runtime_error("Failed to load temporary-wall.png");

  if(!floor_texture.loadFromFile("../../assets/temporary-floor.png"))
    throw std::runtime_error("Failed to load temporary-floor.png");

  if(!door_texture.loadFromFile("../../assets/temporary-door.png"))
    throw std::runtime_error("Failed to load temporary-door.png");

  if(!rock_texture.loadFromFile("../../assets/temporary-rock.png"))
    throw std::runtime_error("Failed to load temporary-rock.png");

  wall_sprite.setTexture(wall_texture);
  floor_sprite.setTexture(floor_texture);
  door_sprite.setTexture(door_texture);
  rock_sprite.setTexture(rock_texture);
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
      } else if (room_layout[y][x] == 3) {
        spriteToDraw = &rock_sprite;
        if(showCollisionBox) {
          debugBox.setSize(sf::Vector2f(tile_size, tile_size));
          debugBox.setPosition(x * tile_size + offsetX, y * tile_size + offsetY);
          debugBox.setFillColor(sf::Color::Transparent);
          debugBox.setOutlineThickness(1.f);
          debugBox.setOutlineColor(sf::Color::Red);
          window.draw(debugBox);
        }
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
      if (room_layout[y][x] == 1 || room_layout[y][x] == 3) {
        b2BodyDef bodyDef {b2DefaultBodyDef()};
        bodyDef.type = b2_staticBody;

        float posX {(x + 0.5f) * (tile_size / PPM) + offsetXinMeter};
        float posY {(y + 0.5f) * (tile_size / PPM) + offsetYinMeter};
        bodyDef.position = (b2Vec2){ posX, posY };

        b2BodyId bodyId {b2CreateBody(worldId, &bodyDef)};

        float scaling {tile_size / 2.0f / PPM};
        b2Polygon boxShape;
        boxShape.vertices[0] = (b2Vec2){-scaling, -scaling};
        boxShape.vertices[1] = (b2Vec2){scaling, -scaling};
        boxShape.vertices[2] = (b2Vec2){scaling, scaling };
        boxShape.vertices[3] = (b2Vec2){ -scaling,  scaling };
        boxShape.count = 4;
        boxShape.radius = 0.01f;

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

std::vector<Room> readRoomData(const char* fileName, b2WorldId myWorldId) {
  std::vector<Room> returnVector;
  std::vector<int> lineData;
  std::string temp;
  int layout[ROOM_HEIGHT][ROOM_WIDTH];
  int parse {0};

  try {
    std::ifstream FileReader(fileName);

    if (!FileReader) {
      std::cerr << "Failed to open file: " << fileName << std::endl;
      perror("C++ error");
      throw 404;
    }

    while (getline(FileReader, temp)) {
      std::stringstream ss(temp);
      int temp2;
      while (ss >> temp2) {
        lineData.push_back(temp2);
      }
    }
    FileReader.close();

    const int roomTileNumber = ROOM_HEIGHT * ROOM_WIDTH;
    /*for (int a {0}; a < lineData.size(); a++) {
      if (a%31 == 0) {
        std::cout << std::endl;
      }
      std::cout << lineData[a] << " ";
    }*/
    std::cout << "heheheha" << std::endl;
    for (int i {0}; i < lineData.size(); i+=roomTileNumber) {
      for (int y {0}; y < ROOM_HEIGHT; y++) {
        for (int x {0}; x < ROOM_WIDTH; x++) {
          layout[y][x] = lineData[parse++];
          std::cout << layout[y][x] << " ";
        } std::cout << std::endl;
      }
      std::cout << "This is what goes into the room." << std::endl;
      Room input {myWorldId, layout};
      returnVector.push_back(input);
    }
  } catch (int e) {
    std::cout << "Error " << e << ": File does not exist.\n";
  }

  return returnVector;
}
