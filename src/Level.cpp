//
// Created by Michael Titze on 03.06.2025.
//

#include "Level.h"

#include <cstdlib>

Level::Level(int maxRoomNumber)
{
    this->maxRoomNumber = maxRoomNumber;
    this->roomNumber = std::rand() % maxRoomNumber;
    this->X = 0;
    this->Y = 0;
    this->north = nullptr;
    this->south = nullptr;
    this->east = nullptr;
    this->west = nullptr;
}

Level::Level(int maxRoomNumber, int roomNumber)
{
    this->maxRoomNumber = maxRoomNumber;
    this->roomNumber = roomNumber;
    this->X = 0;
    this->Y = 0;
    this->north = nullptr;
    this->south = nullptr;
    this->east = nullptr;
    this->west = nullptr;
}

int Level::getRoom()
{
    return this->roomNumber;
}

Level::Level(int maxRoomNumber, Level* parent, int direction)
{
    this->maxRoomNumber = maxRoomNumber;
    this->roomNumber = std::rand() % maxRoomNumber;
    switch (direction%3)
    {
        //Player is going northwards in the parent room
        case 0:
        {
            parent->north = this;
            this->south = parent;
            this->east = nullptr;
            this->west = nullptr;
            this->north = nullptr;

            //this->X = parent->X;
            //this->Y = parent->Y+1;
        }
            //Player is going eastwards in the parent room
            case 1:
        {
            parent->east = this;
            this->west = parent;
            this->south = nullptr;
            this->north = nullptr;
            this->east = nullptr;

            this->X = parent->X+1;
            this->Y = parent->Y;
        }
            //Player is going southwards in the parent room
            case 2:
        {
            parent->south = this;
            this->north = parent;
            this->east = nullptr;
            this->west = nullptr;
            this->south = nullptr;

            this->X = parent->X;
            this->Y = parent->Y-1;
        }
            //Player is going westwards in the parent room
            case 3:
        {
            parent->west = this;
            this->east = parent;
            this->south = nullptr;
            this->north = nullptr;
            this->west = nullptr;

            this->X = parent->X-1;
            this->Y = parent->Y;
        }
    }
}

void Level::setNorth(Level *northernRoom)
{
    this->north = northernRoom;
    northernRoom->south = this;
    northernRoom->X = this->X;
    northernRoom->Y = this->Y + 1;
}

void Level::setEast(Level *easternRoom)
{
    this->east = easternRoom;
    easternRoom->west = this;
    easternRoom->X = this->X + 1;
    easternRoom->Y = this->Y;
}


void Level::setSouth(Level *southernRoom)
{
    this->south = southernRoom;
    southernRoom->north= this;
    southernRoom->X = this->X;
    southernRoom->Y = this->Y - 1;
}

void Level::setWest(Level *westernRoom)
{
    this->west = westernRoom;
    westernRoom->east = this;
    westernRoom->X = this->X - 1;
    westernRoom->Y = this->Y;
}

Level* Level::getNorth()
{
    return this->north;
}

Level* Level::getEast()
{
    return this->east;
}

Level* Level::getSouth()
{
    return this->south;
}

Level* Level::getWest()
{
    return this->west;
}

int Level::getMapX()
{
    return this->X;
}

int Level::getMapY()
{
    return this->Y;
}