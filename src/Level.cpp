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
    this->depth = 10;
    this->X = 0;
    this->Y = 0;
    this->blockNorth = false;
    this->blockSouth = false;
    this->blockEast = false;
    this->blockWest = false;
    this->north = nullptr;
    this->south = nullptr;
    this->east = nullptr;
    this->west = nullptr;
}

Level::Level(int maxRoomNumber, int roomNumber)
{
    this->maxRoomNumber = maxRoomNumber;
    this->roomNumber = roomNumber;
    this->depth = 10;
    this->X = 0;
    this->Y = 0;
    this->blockNorth = false;
    this->blockSouth = false;
    this->blockEast = false;
    this->blockWest = false;
    this->north = nullptr;
    this->south = nullptr;
    this->east = nullptr;
    this->west = nullptr;
}

int Level::getDepth()
{
    return this->depth;
}

void Level::setDepth(int depth)
{
    this->depth = depth;
}


int Level::getRoom()
{
    return this->roomNumber;
}

Level::Level(int maxRoomNumber, Level* parent, int direction)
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
}

void Level::setNorth(Level *northernRoom)
{
    //this->setDepth(this->getDepth() - 1);
    this->north = northernRoom;
    northernRoom->south = this;
    northernRoom->X = this->X;
    northernRoom->Y = this->Y + 1;
    northernRoom->setDepth(this->getDepth());
}

void Level::setEast(Level *easternRoom)
{
    //this->setDepth(this->getDepth() - 1);
    this->east = easternRoom;
    easternRoom->west = this;
    easternRoom->X = this->X + 1;
    easternRoom->Y = this->Y;
    easternRoom->setDepth(this->getDepth());
}


void Level::setSouth(Level *southernRoom)
{
    //this->setDepth(this->getDepth() - 1);
    this->south = southernRoom;
    southernRoom->north= this;
    southernRoom->X = this->X;
    southernRoom->Y = this->Y - 1;
    southernRoom->setDepth(this->getDepth());
}

void Level::setWest(Level *westernRoom)
{
    //this->setDepth(this->getDepth() - 1);
    this->west = westernRoom;
    westernRoom->east = this;
    westernRoom->X = this->X - 1;
    westernRoom->Y = this->Y;
    westernRoom->setDepth(this->getDepth());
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

void Level::euclidifier(std::vector<Level*> ptr)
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
}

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

Level Level::changeRoom(b2WorldId m_WorldId, int dir)
{
    std::vector<Room> room_list = readRoomData("../../assets/rooms/roomlist.txt", m_WorldId);
    int room_index = this->getRoom();
    int searchX;
    int searchY;
    
    switch (dir)
    {
        case 0:
        {
            if (room_list[room_index].getIsRoomLoaded())
            {
                room_index = this->getRoom();
                room_list[room_index].unload();
                room_list[room_index].setIsRoomLoaded(false);
                if (this->getNorth() == nullptr)
                {
                    if (this->getDepth() != 0)
                    {
                        Level tempRoom {static_cast<int>(room_list.size())};
                        room_list[room_index].load();
                        room_list[room_index].setIsRoomLoaded(true);
                        return tempRoom;
                    }
                }
                else
                {
                    return *this->getNorth();
                }
            }
        }
        case 1:
        {
            if (room_list[room_index].getIsRoomLoaded())
            {
                room_index = this->getRoom();
                room_list[room_index].unload();
                room_list[room_index].setIsRoomLoaded(false);
                if (this->getWest() == nullptr)
                {
                    if (this->getDepth() != 0)
                    {
                        Level tempRoom {static_cast<int>(room_list.size())};
                        room_list[room_index].load();
                        room_list[room_index].setIsRoomLoaded(true);
                        return tempRoom;
                    }
                }
                else
                {
                    return *this->getWest();
                }
            }
        }
        case 2:
        {
            if (room_list[room_index].getIsRoomLoaded())
            {
                room_index = this->getRoom();
                room_list[room_index].unload();
                room_list[room_index].setIsRoomLoaded(false);
                if (this->getEast() == nullptr)
                {
                    if (this->getDepth() != 0)
                    {
                        Level tempRoom {static_cast<int>(room_list.size())};
                        room_list[room_index].load();
                        room_list[room_index].setIsRoomLoaded(true);
                        return tempRoom;
                    }
                }
                else
                {
                    return *this->getEast();
                }
            }
        }
        case 3:
        {
            if (room_list[room_index].getIsRoomLoaded())
            {
                room_index = this->getRoom();
                room_list[room_index].unload();
                room_list[room_index].setIsRoomLoaded(false);
                if (this->getSouth() == nullptr)
                {
                    if (this->getDepth() != 0)
                    {
                        Level tempRoom {static_cast<int>(room_list.size())};
                        room_list[room_index].load();
                        room_list[room_index].setIsRoomLoaded(true);
                        return tempRoom;
                    }
                }
                else
                {
                    return *this->getSouth();
                }
            }
        }
    }


}
