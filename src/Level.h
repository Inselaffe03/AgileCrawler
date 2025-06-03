//
// Created by Michael Titze on 03.06.2025.
//

#ifndef LEVEL_H
#define LEVEL_H



class Level {
public:
    int roomNumber;
    int maxRoomNumber;
    int X;
    int Y;
    int levelIndex;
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
    void setLevelIndex(int levelIndex);
    int getLevelIndex();
};



#endif //LEVEL_H
