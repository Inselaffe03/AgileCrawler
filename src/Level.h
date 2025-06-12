//
// Created by Michael Titze on 03.06.2025.
//

#ifndef LEVEL_H
#define LEVEL_H
#include <vector>
#include <box2d/id.h>

class Level {
public:
    int depth;
    int roomNumber;
    int maxRoomNumber;
    int X;
    int Y;

    bool blockWest;
    bool blockEast;
    bool blockNorth;
    bool blockSouth;

    Level *west;
    Level *east;
    Level *north;
    Level *south;
    Level(int maxRoomNumber, int roomNumber);
    Level(int maxRoomNumber);
    Level(int maxRoomNumber, Level* parent, int direction);

    int getDepth();
    void setDepth(int depth);
    int getRoom();

    void setNorth(Level* northernRoom);
    void setEast(Level* easternRoom);
    void setSouth(Level* southernRoom);
    void setWest(Level* westernRoom);

    Level* getNorth();
    Level* getEast();
    Level* getSouth();
    Level* getWest();

    int getMapX();
    int getMapY();

    void blockadeNorth(bool block);
    bool isBlockadeNorth();
    void blockadeEast(bool block);
    bool isBlockadeEast();
    void blockadeSouth(bool block);
    bool isBlockadeSouth();
    void blockadeWest(bool block);
    bool isBlockadeWest();

    void euclidifier(std::vector<Level*> ptr);

    bool operator==(Level* other) const;

    Level changeRoom(b2WorldId m_WorldId, int dir);
};


#endif //LEVEL_H
