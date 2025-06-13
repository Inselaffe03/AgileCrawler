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
    this->maxRoomNumber = maxRoomNumber;
    this->roomNumber = std::rand() % maxRoomNumber;
    this->X = 0;
    this->Y = 0;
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
    this->maxRoomNumber = maxRoomNumber;
    this->roomNumber = roomNumber;
    this->X = 0;
    this->Y = 0;
    this->blockNorth = false;
    this->blockSouth = false;
    this->blockEast = false;
    this->blockWest = false;
    this->north = -1;
    this->south = -1;
    this->east = -1;
    this->west = -1;
}

int Level::getRoom()
{
    return this->roomNumber;
}

/**Level::Level(int maxRoomNumber, Level* parent, int direction)
{
    this->maxRoomNumber = maxRoomNumber;
    this->roomNumber = std::rand() % maxRoomNumber;
    this->depth = 10;
    this->blockNorth = false;
    this->blockSouth = false;
    this->blockEast = false;
    this->blockWest = false;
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
}**/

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

/**void Level::euclidifier(std::vector<Level*> ptr)
{
    for (auto & i : ptr)
    {
        if (i->getMapX() == this->getMapX())
        {
            if ( i->getMapY()-this->getMapY() == 1 and this->getNorth() == nullptr)
            {
                i->south = this;
                this->north = i;

                if (this->blockNorth or i->blockNorth)
                {
                    //this->blockadeNorth(true);
                    //i->blockadeNorth(true);
                }
            }


            if (i->getMapY()-this->getMapY() == -1 and this->getSouth() == nullptr)
            {
                i->north = this;
                this->south = i;

                if (this->blockSouth or i->blockSouth)
                {
                    //this->blockadeSouth(true);
                    //i->blockadeSouth(true);
                }
            }
        }

        if (i->getMapY() == this->getMapY())
        {
            if (i->getMapX()-this->getMapX() == 1 and this->getEast() == nullptr)
            {
                i->west = this;
                this->east = i;

                if (this->blockEast or i->blockEast)
                {
                    //this->blockadeEast(true);
                    //i->blockadeEast(true);
                }
            }

            if (i->getMapX()-this->getMapX() == -1 and this->getWest() == nullptr)
            {
                i->east = this;
                this->west = i;

                if (this->blockWest or i->blockWest)
                {
                    //this->blockadeWest(true);
                    //i->blockadeWest(true);
                }
            }
        }
    }
}**/

bool Level::operator==(Level* other) const
{
    if (this ==  other)
    {
        return true;
    }
    else
    {
        return false;
    }
}