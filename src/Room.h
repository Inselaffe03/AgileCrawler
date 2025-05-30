//Room.h

/*includes*/
//SFML
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

//box2d
#include "box2d/box2d.h"

/*Globals*/
#include "Constants.h"

#ifndef ROOM_H
#define ROOM_H

class Room {
private:
    int room_layout[ROOM_HEIGHT][ROOM_WIDTH];
    sf::Texture wall_texture;
    sf::Sprite wall_sprite;
    sf::Texture floor_texture;
    sf::Sprite floor_sprite;
    sf::Texture door_texture;
    sf::Sprite door_sprite;
    sf::Texture rock_texture;
    sf::Sprite rock_sprite;
    b2WorldId worldId;
    std::vector<b2BodyId> collisionBodies;
    bool showCollisionBox {false};
    bool isRoomLoaded {false};
public:
    const int tile_size {TILE_SIZE};
    const int room_width {ROOM_WIDTH};
    const int room_height {ROOM_HEIGHT};
    Room(b2WorldId myWorldId);
    Room(b2WorldId myWorldId, int layout[ROOM_HEIGHT][ROOM_WIDTH]);
    Room(const Room& copy);
    ~Room();
    void render(sf::RenderWindow &window, int offsetX, int offsetY);
    void load(int offsetX, int offsetY);
    void unload();
    bool getIsRoomLoaded();
    void setIsRoomLoaded(bool value);
    void loadSprites();
};

std::vector<Room> readRoomData(const char* fileName, b2WorldId myWorldId);

#endif //ROOM_H
