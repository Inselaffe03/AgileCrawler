//Room.h

/*includes*/
//c++
#include <vector>

//SFML
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

//box2d
#include "box2d/box2d.h"

//customs
#include "entities/staticEntities/ItemContainer.h"
#include "entities/staticEntities/NPC/experienceNPC.h"
#include "entities/staticEntities/NPC/itemNPC.h"
#include "Items/Item.h"

/*Globals*/
#include "Constants.h"
#include "Level.h"


#ifndef ROOM_H
#define ROOM_H

class Room
{
private:
    sf::Texture wall_texture, floor_texture, rock_texture, door_texture0, door_texture1, door_texture2, door_texture3, ladder_texture;
    sf::Sprite wall_sprite, floor_sprite, rock_sprite, door_sprite0, door_sprite1, door_sprite2, door_sprite3, ladder_sprite;
    b2WorldId worldId;
    std::vector<b2BodyId> collisionBodies;
    bool showCollisionBox {false};
    bool isRoomLoaded {false};
    bool isRoomCleared {false};
public:
    int room_layout[ROOM_HEIGHT][ROOM_WIDTH];
    const int tile_size {TILE_SIZE};
    const int room_width {ROOM_WIDTH};
    const int room_height {ROOM_HEIGHT};
    std::vector<b2Vec2> enemy_spawns, chest_spawns, trader_spawns, trainer_spawns;
    b2Vec2 player_spawn, east_spawn, west_spawn, south_spawn, north_spawn;
    std::vector<b2Vec2> door_positions, ladder_positions;
    std::vector<Entity::itemNPC*> traders_in_room;
    std::vector<Entity::experienceNPC*> trainers_in_room;
    std::vector<Entity::ItemContainer*> chests_in_room;
    std::vector<std::vector<std::shared_ptr<Item>>> items_in_chests;
    std::vector<std::vector<int>> item_amounts;
    Room(b2WorldId myWorldId);
    Room(b2WorldId myWorldId, int layout[ROOM_HEIGHT][ROOM_WIDTH]);
    Room(const Room& copy);
    ~Room();
    void render(sf::RenderWindow &window, Level level);
    void load();
    void unload();
    bool getIsRoomLoaded();
    void setIsRoomLoaded(bool value);
    bool getIsRoomCleared();
    void setIsRoomCleared(bool value);
    void loadSprites();
    void setSpawnVectors();
    b2Vec2 getPositionInMeters(int x, int y);
    int getNumberOfEnemySpawns();
    int getNumberOfChestSpawns();
    int getNumberOfTraderSpawns();
    int getNumberOfTrainerSpawns();
    std::pair<int, int> getTilePosition(b2Vec2 positionInMeters);
    std::vector<b2ShapeId> m_segmentShapes;
};

std::vector<Room> readRoomData(const char* fileName, b2WorldId myWorldId);
void writeRoomData(Room room, const char* fileName);

#endif //ROOM_H
