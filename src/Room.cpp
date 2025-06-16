//Room.cpp

/*includes*/
//c++
#include <stdexcept>
#include <sstream>
#include <iomanip>
#include <fstream>
#include <iostream>
#include <array>

//SFML
#include "SFML/Graphics/RectangleShape.hpp"

//custom
#include "Room.h"

Room::Room(b2WorldId myWorldId) : room_layout
{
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
   * 9 = ladder spawn
   */
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
}, worldId {myWorldId}
{
  setIsRoomCleared(true);
  setSpawnVectors();
  loadSprites();
}

Room::Room(b2WorldId myWorldId, int layout[ROOM_HEIGHT][ROOM_WIDTH]) : worldId {myWorldId}
{
  for (int y {0}; y < room_height; y++)
  {
    for (int x {0}; x < room_width; x++)
    {
      room_layout[y][x] = layout[y][x];
    }
  }
  setSpawnVectors();
  loadSprites();
}

Room::Room(const Room& copy)
{
  worldId = copy.worldId;
  for (int y {0}; y < room_height; y++)
  {
    for (int x {0}; x < room_width; x++)
    {
      room_layout[y][x] = copy.room_layout[y][x];
    }
  }
  setSpawnVectors();
  loadSprites();
}

Room::~Room()
{
  unload();
}

void Room::render(sf::RenderWindow &window, Level level) {
{
  sf::RectangleShape debugBox;
  for (int y {0}; y < room_height; ++y)
  {
    for (int x {0}; x < room_width; ++x)
    {
      sf::Sprite* spriteToDraw {nullptr};

      if (room_layout[y][x] == 1)
      {
        spriteToDraw = &wall_sprite;
        if(showCollisionBox)
        {
          debugBox.setSize(sf::Vector2f(tile_size, tile_size));
          debugBox.setPosition(x * tile_size + OFFSETX, y * tile_size + OFFSETY);
          debugBox.setFillColor(sf::Color::Transparent);
          debugBox.setOutlineThickness(1.f);
          debugBox.setOutlineColor(sf::Color::Red);
          window.draw(debugBox);
        }
      }
      else if (room_layout[y][x] == 2)
      {
        b2Vec2 temp_math {getPositionInMeters(x, y)};
        int int_door_x {static_cast<int>(temp_math.x)};
        int int_door_y {static_cast<int>(temp_math.y)};
        int door_key {int_door_x + int_door_y};
        switch (door_key)
          {
          case (26): //North
            if (!level.isBlockadeNorth())
            {
              spriteToDraw = &door_sprite0;
            }
            else
            {
              spriteToDraw = &wall_sprite;
            }
          break;
          case (16): //West
            if (!level.isBlockadeWest())
            {
              spriteToDraw = &door_sprite1;
            }
            else
            {
              spriteToDraw = &wall_sprite;
            }
          break;
          case (67): //East
            if (!level.isBlockadeEast())
            {
              spriteToDraw = &door_sprite2;
            }
            else
            {
              spriteToDraw = &wall_sprite;
            }
          break;
          case (55):
            if (!level.isBlockadeSouth())
            {
              spriteToDraw = &door_sprite3;
            }
            else
            {
              spriteToDraw = &wall_sprite;
            }
          break;
        }
      } else if (room_layout[y][x] == 3)
      {
        spriteToDraw = &rock_sprite;
        if(showCollisionBox) {
          debugBox.setSize(sf::Vector2f(tile_size, tile_size));
          debugBox.setPosition(x * tile_size + OFFSETX, y * tile_size + OFFSETY);
          debugBox.setFillColor(sf::Color::Transparent);
          debugBox.setOutlineThickness(1.f);
          debugBox.setOutlineColor(sf::Color::Red);
          window.draw(debugBox);
        }
      } else if (room_layout[y][x] == 9)
      {
        spriteToDraw = &ladder_sprite;
      } else
      {
        spriteToDraw = &floor_sprite;
      }

      spriteToDraw->setPosition(x * tile_size + OFFSETX, y * tile_size + OFFSETY);
      window.draw(*spriteToDraw);
    }
  }
}

void Room::load()
{
  float offsetXinMeter {OFFSETX / PPM};
  float offsetYinMeter {OFFSETY / PPM};
  float tileWidth {TILE_SIZE / PPM};
  float tileHeight {TILE_SIZE / PPM};

  for (int y {0}; y < room_height; y++)
  {
    for (int x {0}; x < room_width; x++)
    {
      if (room_layout[y][x] == 1 || room_layout[y][x] == 3)
      {
        b2BodyDef boundaryDef = b2DefaultBodyDef();
        boundaryDef.position = b2Vec2{0.0f, 0.0f};
        b2BodyId boundaryId = b2CreateBody(worldId, &boundaryDef);
        collisionBodies.push_back(boundaryId);

        b2ShapeDef shapeDef = b2DefaultShapeDef();
        shapeDef.material.friction = 0.3f;

        std::array<b2Segment, 4> edges = {
          b2Segment{
                            {offsetXinMeter + x * tileWidth, tileHeight + offsetYinMeter + y * tileHeight},
                            {tileWidth + offsetXinMeter + x * tileWidth, tileHeight + offsetYinMeter + y * tileHeight}
          },
          b2Segment{
                            {offsetXinMeter + x * tileWidth, offsetYinMeter + y * tileHeight},
                            {tileWidth + offsetXinMeter + x * tileWidth, offsetYinMeter + y * tileHeight}
          },
          b2Segment{
                            {offsetXinMeter + x * tileWidth, offsetYinMeter + y * tileHeight},
                            {offsetXinMeter + x * tileWidth, tileHeight + offsetYinMeter + y * tileHeight}
          },
          b2Segment{
                            {tileWidth + offsetXinMeter + x * tileWidth, offsetYinMeter + y * tileHeight},
                            {tileWidth + offsetXinMeter + x * tileWidth, tileHeight + offsetYinMeter + y * tileHeight}
          }
        };
        for (auto& e : edges)
        {
          m_segmentShapes.emplace_back(b2CreateSegmentShape(boundaryId, &shapeDef, &e));
        }
      }
    }
  }
}

void Room::unload()
{
  for (auto bodyId : collisionBodies)
  {
    if (b2Body_IsValid(bodyId))
    {
      b2DestroyBody(bodyId);
    }
  }
  collisionBodies.clear();
}

bool Room::getIsRoomLoaded()
{
  return isRoomLoaded;
}

void Room::setIsRoomLoaded(bool value)
{
  isRoomLoaded = value;
}

bool Room::getIsRoomCleared()
{
  return isRoomCleared;
}

void Room::setIsRoomCleared(bool value)
{
  if (value == true)
  {
    for (int y {0}; y<room_height; y++)
    {
      for (int x {0}; x<room_width; x++)
      {
        if (room_layout[y][x] == 4)
        {
          room_layout[y][x] = 0;
        }
      }
    } enemy_spawns.clear();
  }
  isRoomCleared = value;
}

std::vector<Room> readRoomData(const char* fileName, b2WorldId myWorldId)
{
  std::vector<Room> returnVector;
  std::vector<int> lineData;
  std::string temp;
  int layout[ROOM_HEIGHT][ROOM_WIDTH];
  int parse {0};

  try
  {
    std::ifstream FileReader(fileName);

    if (!FileReader)
    {
      throw 404;
    }

    while (getline(FileReader, temp))
    {
      std::stringstream ss(temp);
      int temp2;
      while (ss >> temp2)
      {
        lineData.push_back(temp2);
      }
    }
    FileReader.close();

    const int roomTileNumber = ROOM_HEIGHT * ROOM_WIDTH;

    for (int i {0}; i < lineData.size(); i+=roomTileNumber)
    {
      for (int y {0}; y < ROOM_HEIGHT; y++)
      {
        for (int x {0}; x < ROOM_WIDTH; x++)
        {
          layout[y][x] = lineData[parse++];
        }
      }
      Room input {myWorldId, layout};
      returnVector.push_back(input);
    }
  } catch (int e)
  {
    std::cout << "Error " << e << ": File '" << fileName << "' does not exist.\n";
  }

  return returnVector;
}

void Room::loadSprites()
{
  if(!wall_texture.loadFromFile("../../assets/wall.png"))
    throw std::runtime_error("Failed to load wall.png");

  if(!floor_texture.loadFromFile("../../assets/floor.png"))
    throw std::runtime_error("Failed to load floor.png");

  if(!door_texture0.loadFromFile("../../assets/door0.png"))
    throw std::runtime_error("Failed to load door0.png");

  if(!door_texture1.loadFromFile("../../assets/door1.png"))
    throw std::runtime_error("Failed to load door1.png");

  if(!door_texture2.loadFromFile("../../assets/door2.png"))
    throw std::runtime_error("Failed to load door2.png");

  if(!door_texture3.loadFromFile("../../assets/door3.png"))
    throw std::runtime_error("Failed to load door3.png");

  if(!rock_texture.loadFromFile("../../assets/rock.png"))
    throw std::runtime_error("Failed to load rock.png");

  if(!ladder_texture.loadFromFile("../../assets/ladder.png"))
    throw std::runtime_error("Failed to load ladder.png");

  wall_sprite.setTexture(wall_texture);
  floor_sprite.setTexture(floor_texture);
  door_sprite0.setTexture(door_texture0);
  door_sprite1.setTexture(door_texture1);
  door_sprite2.setTexture(door_texture2);
  door_sprite3.setTexture(door_texture3);
  rock_sprite.setTexture(rock_texture);
  ladder_sprite.setTexture(ladder_texture);
}

int Room::getNumberOfEnemySpawns()
{
  int number {0};
  for (int y {0}; y<room_height; y++)
  {
    for (int x {0}; x<room_width; x++)
    {
      if (room_layout[y][x] == 4)
      {
        number++;
      }
    }
  } return number;
}

int Room::getNumberOfChestSpawns()
{
  int number {0};
  for (int y {0}; y<room_height; y++)
  {
    for (int x {0}; x<room_width; x++)
    {
      if (room_layout[y][x] == 5)
      {
        number++;
      }
    }
  } return number;
}

int Room::getNumberOfTraderSpawns()
{
  int number {0};
  for (int y {0}; y<room_height; y++)
  {
    for (int x {0}; x<room_width; x++)
    {
      if (room_layout[y][x] == 6)
      {
        number++;
      }
    }
  } return number;
}

int Room::getNumberOfTrainerSpawns()
{
  int number {0};
  for (int y {0}; y<room_height; y++)
  {
    for (int x {0}; x<room_width; x++)
    {
      if (room_layout[y][x] == 7)
      {
        number++;
      }
    }
  } return number;
}

void Room::setSpawnVectors()
{
  for (int y {0}; y<room_height; y++)
  {
    for (int x {0}; x<room_width; x++)
    {
      if (room_layout[y][x] == 4)
      {
        enemy_spawns.push_back({getPositionInMeters(x, y)});
      } else if (room_layout[y][x] == 5)
      {
        chest_spawns.push_back({getPositionInMeters(x, y)});
      } else if (room_layout[y][x] == 6)
      {
        trader_spawns.push_back({getPositionInMeters(x, y)});
      } else if (room_layout[y][x] == 7)
      {
        trainer_spawns.push_back({getPositionInMeters(x, y)});
      } else if (room_layout[y][x] == 8)
      {
        player_spawn = getPositionInMeters(x, y);
        north_spawn = getPositionInMeters(x, y-7);
        south_spawn = getPositionInMeters(x, y+7);
        east_spawn = getPositionInMeters(x+14, y);
        west_spawn = getPositionInMeters(x-14, y);
      } else if (room_layout[y][x] == 9) {
        ladder_positions.push_back(getPositionInMeters(x, y));
      } else if (room_layout[y][x] == 2)
      {
        door_positions.push_back(getPositionInMeters(x, y));
      }
    }
  }
}

b2Vec2 Room::getPositionInMeters(int x, int y)
{
  float offsetXinMeter {OFFSETX / PPM};
  float offsetYinMeter {OFFSETY / PPM};
  return {offsetXinMeter + x * TILE_SIZE/PPM + TILE_SIZE/2/PPM, offsetYinMeter + y * TILE_SIZE/PPM + TILE_SIZE/2/PPM};
}

void writeRoomData(Room room, const char* fileName)
{
  try
  {
    std::ofstream saveFile(fileName, std::ios::app);

    if (!saveFile)
    {
      throw 404;
    }

    for (int y {0}; y<room.room_height; y++)
    {
      for (int x {0}; x<room.room_width; x++)
      {
        saveFile << room.room_layout[y][x] << " ";
      } saveFile << std::endl;
    }
    saveFile.close();
  } catch (int e)
  {
    std::cout << "Error " << e << ": File '" << fileName << "' does not exist.\n";
  }
}

std::pair<int, int> Room::getTilePosition(b2Vec2 positionInMeters)
{
  float offsetXinMeter {OFFSETX / PPM};
  float offsetYinMeter {OFFSETY / PPM};

  // Calculate tile position, accounting for offset and center-of-tile placement
  int tileX = static_cast<int>((positionInMeters.x - offsetXinMeter - TILE_SIZE/2/PPM) / (TILE_SIZE/PPM) + 0.5f);
  int tileY = static_cast<int>((positionInMeters.y - offsetYinMeter - TILE_SIZE/2/PPM) / (TILE_SIZE/PPM) + 0.5f);

  // Clamp values to valid range
  tileX = std::max(0, std::min(tileX, ROOM_WIDTH - 1));
  tileY = std::max(0, std::min(tileY, ROOM_HEIGHT - 1));

  return {tileX, tileY};
}
