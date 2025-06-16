//
// Created by Michael Titze on 03.06.2025.
//

#include "Level.h"

#include <cstdlib>
#include <iostream>
#include <vector>
#include <bits/ostream.tcc>
#include "Room.h"

Level::Level(int maxRoomNumber)
{
    this->depth = 1;
    this->roomSet = 1;
    this->maxRoomNumber = maxRoomNumber;
    this->roomNumber = std::rand() % maxRoomNumber;
    this->X = 0;
    this->Y = 0;
    this->revisit = false;
    this->blockNorth = false;
    this->blockSouth = false;
    this->blockEast = false;
    this->blockWest = false;
    this->north = -1;
    this->south = -1;
    this->east = -1;
    this->west = -1;
}

Level::Level(int maxRoomNumber, int roomNumber)
{
    this->depth = 1;
    this->roomSet = 1;
    this->maxRoomNumber = maxRoomNumber;
    this->roomNumber = roomNumber;
    this->X = 0;
    this->Y = 0;
    this->revisit = false;
    this->blockNorth = false;
    this->blockSouth = false;
    this->blockEast = false;
    this->blockWest = false;
    this->north = -1;
    this->south = -1;
    this->east = -1;
    this->west = -1;
}

int Level::getDepth()
{
    return this->depth;
}

void Level::setDepth(int depth)
{
    this->depth = depth;
}



int Level::getRoomSet()
{
    return this->roomSet;
}

void Level::setRoomSet(int roomSet)
{
    if (roomSet == 2)
    {
        this->roomNumber = 0;
    }
    this->roomSet = roomSet;
}

void Level::rerollRoom(int roomSet)
{
    this->roomNumber = std::rand() % roomSet;
    this->maxRoomNumber = roomSet;
}

int Level::getRoom()
{
    return this->roomNumber;
}


void Level::setNorth(int northernRoom)
{
    this->north = northernRoom;
}

void Level::setEast(int easternRoom)
{
    this->east = easternRoom;
}


void Level::setSouth(int southernRoom)
{
    this->south = southernRoom;
}

void Level::setWest(int westernRoom)
{
    this->west = westernRoom;
}

int Level::getNorth()
{
    return this->north;
}

int Level::getEast()
{
    return this->east;
}

int Level::getSouth()
{
    return this->south;
}

int Level::getWest()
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

void Level::setMapX(int mapX)
{
    this->X = mapX;
}

void Level::setMapY(int mapY)
{
    this->Y = mapY;
}

void Level::blockadeEast(bool block)
{
    this->blockEast = block;
}

bool Level::isBlockadeEast()
{
    return this->blockEast;
}


void Level::blockadeNorth(bool block)
{
    this->blockNorth = block;
}

bool Level::isBlockadeNorth()
{
    return this->blockNorth;
}

void Level::blockadeSouth(bool block)
{
    this->blockSouth = block;
}

bool Level::isBlockadeSouth()
{
    return this->blockSouth;
}

void Level::blockadeWest(bool block)
{
    this->blockWest = block;
}

bool Level::isBlockadeWest()
{
    return this->blockWest;
}
