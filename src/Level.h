//
// Created by Michael Titze on 03.06.2025.
//

#ifndef LEVEL_H
#define LEVEL_H
#include <vector>
#include <box2d/id.h>

class Level {
    int depth;
    int roomNumber;
    int maxRoomNumber;
    int roomSet;
    int X;
    int Y;

    bool revisit;
    bool blockWest;
    bool blockEast;
    bool blockNorth;
    bool blockSouth;

    int north;
    int south;
    int west;
    int east;

public:
    Level(int maxRoomNumber, int roomNumber);
    Level(int maxRoomNumber);
    //Level(int maxRoomNumber, Level* parent, int direction);

    ///
    /// Depth is derived from size in levelGenerator, and describes the REMAINING DEPTH in a Branch. Should be 0 if a Room has 4 Neighbors
    int getDepth();
    void setDepth(int depth);

    ///
    /// Roomset is refered to in levelGenerator, its an internal shorthand to load room-files
    int getRoomSet();
    void setRoomSet(int roomSet);
    void rerollRoom(int roomSet);

    ///
    /// @return
    ///returns the position of the Room in its room-vector
    int getRoom();

    ///
    /// writes the Position of the neighboring room inside the Vector
    void setNorth(int northernRoom);
    void setEast(int easternRoom);
    void setSouth(int southernRoom);
    void setWest(int westernRoom);

    ///
    /// @return
    /// returns the index within the levelGenerator Vector, that the corresponding Rooms neighbor is saved in
    int getNorth();
    int getEast();
    int getSouth();
    int getWest();

    ///
    /// @return
    /// reads and writes the Grid-coordinates of a Room within the Level. Used primarily for levelGenerator::euclidifier
    int getMapX();
    int getMapY();
    void setMapX(int mapX);
    void setMapY(int mapY);

    ///
    /// @param block
    /// Used to block of passage or check whether passage is blocked
    void blockadeNorth(bool block);
    bool isBlockadeNorth();
    void blockadeEast(bool block);
    bool isBlockadeEast();
    void blockadeSouth(bool block);
    bool isBlockadeSouth();
    void blockadeWest(bool block);
    bool isBlockadeWest();
};


#endif //LEVEL_H
