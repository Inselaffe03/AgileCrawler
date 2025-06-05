//
// Created by Michael Titze on 03.06.2025.
//

#ifndef LEVEL_H
#define LEVEL_H
#include <vector>


class Level {
public:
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
    void blockadeEast(bool block);
    void blockadeSouth(bool block);
    void blockadeWest(bool block);

    void euclidifier(std::vector<Level> level, std::vector<Level*> ptr);
};



#endif //LEVEL_H
