//
// Created by Michael Titze on 12.06.2025.
//

#ifndef LEVELGENERATOR_H
#define LEVELGENERATOR_H
#include <vector>

#include "Level.h"
#include "Room.h"


class levelGenerator {
    b2WorldId m_WorldId;
    Level tempRoom;
    std::vector<Level> levels;
    int level_index;
    int room_index;
    Level* searchTarget;
    std::vector<Level*> levelsPointer;
    std::vector<Room> room_list;
public:
    levelGenerator(b2WorldId worldId);
    void euclidifier(int newRoom);

    Room* currentRoom;
    void loadRoom(bool);
    bool isRoomLoaded();
    Level currentLevel();

    void goNorth();
    void goEast();
    void goSouth();
    void goWest();

    void render(sf::RenderWindow& window);
};



#endif //LEVELGENERATOR_H
