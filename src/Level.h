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

    int getDepth();
    void setDepth(int depth);
    int getRoomSet();
    void setRoomSet(int roomSet);
    int getRoom();

    void setNorth(int northernRoom);
    void setEast(int easternRoom);
    void setSouth(int southernRoom);
    void setWest(int westernRoom);

    int getNorth();
    int getEast();
    int getSouth();
    int getWest();

    int getMapX();
    int getMapY();
    void setMapX(int mapX);
    void setMapY(int mapY);

    void blockadeNorth(bool block);
    bool isBlockadeNorth();
    void blockadeEast(bool block);
    bool isBlockadeEast();
    void blockadeSouth(bool block);
    bool isBlockadeSouth();
    void blockadeWest(bool block);
    bool isBlockadeWest();

    //void euclidifier(std::vector<Level*> ptr);

    bool operator==(Level* other) const;
};


#endif //LEVEL_H
