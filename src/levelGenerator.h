//
// Created by Michael Titze on 12.06.2025.
//

#ifndef LEVELGENERATOR_H
#define LEVELGENERATOR_H
#include <vector>

#include "Level.h"
#include "Room.h"


class levelGenerator {
    int size;
    b2WorldId m_WorldId;
    Level tempRoom;
    std::vector<Level> levels;
    int level_index;
    int room_index;
    Level* searchTarget;
    std::vector<Level*> levelsPointer;
    std::vector<Room> startRoom;
    std::vector<Room>* room_list {nullptr};
    std::vector<Room> start_room_list;
    std::vector<Room> standard_room_list;
    std::vector<Room> end_room_list;
    std::vector<Room> shop_room_list;

public:
    ///
    /// @param worldId
    /// @param size
    /// Generates the Initial Room of the Level and gives it size amount of Generation points
    explicit levelGenerator(b2WorldId worldId, int size);

    ///
    /// @param newRoom
    /// connects a Room to any Room that should connect if they were on a Grid. Named after Euclid, who discribed the Geometry of the Grid
    void euclidifier(int newRoom);

    ///
    /// @param newRoom
    /// @param oldRoom
    /// passes along some of the weight from oldRoom to newRoom. Will pass along all weight if its the only option
    void weightDistributor(int newRoom, int oldRoom);


    Room* currentRoom;

    ///
    /// @param load
    /// loads Rooms
    void loadRoom(bool load);

    ///
    /// @return
    /// returns whether the room is loaded
    bool isRoomLoaded();

    ///
    ///loads the txt-files corresponding to an integer stored in the Level-class
    void loadRoomSet(Level level);

    ///
    /// @return
    /// returns the current level
    Level currentLevel();

    ///
    ///changes the Rooms, generates a new one if none is given, automatically attaches it to neighboring rooms
    void goSpawn();
    void goEnd();
    void goShop();
    void goNorth();
    void goEast();
    void goSouth();
    void goWest();

    ///
    /// @param window
    /// renders the Room onto Window
    void render(sf::RenderWindow& window);

    void generateRequiredRooms(int x, int y);
};



#endif //LEVELGENERATOR_H
