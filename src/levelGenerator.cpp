//
// Created by Michael Titze on 12.06.2025.
//

#include "levelGenerator.h"

#include <iostream>
#include <ostream>
#include <string>

levelGenerator::levelGenerator(b2WorldId worldId, int size): tempRoom(static_cast<int>(room_list.size()), 0), searchTarget(nullptr)
{
    this->m_WorldId = worldId;
    this->room_list = readRoomData("../../assets/rooms/startroom.txt", worldId);
    this->tempRoom = Level(static_cast<int>(room_list.size()), 0);
    this->tempRoom.setRoomSet(0);
    this->levels.push_back(tempRoom);
    this->levelsPointer.push_back(&levels[0]);
    this->level_index = 0;
    this->room_index = levels[0].getRoom();

    this->currentRoom = &room_list[room_index];

    currentRoom->setIsRoomCleared(true);
    currentRoom->load();
    currentRoom->setIsRoomLoaded(true);

    std::cout << "[" << levels[level_index].getMapX() << "|" << levels[level_index].getMapY() << "] " << &levels[level_index] << std::endl;
    std::cout << "---North:" << levels[level_index].getNorth() << std::endl;
    std::cout << "---South:" << levels[level_index].getSouth() << std::endl;
    std::cout << "---East:" << levels[level_index].getEast() << std::endl;
    std::cout << "---West:" << levels[level_index].getWest() << std::endl;
}

void levelGenerator::euclidifier(int newRoom)
{
    if (levels[newRoom].getNorth() == -1 || levels[newRoom].getSouth() == -1 || levels[newRoom].getEast() == -1 || levels[newRoom].getWest() == -1)
    {
        for (int x = 0; x < levels.size(); x++)
        {
            if (levels[x].getMapX() == levels[newRoom].getMapX())
            {
                if (levels[x].getMapY() - levels[newRoom].getMapY() == 1)
                {
                    levels[newRoom].setNorth(x);
                    levels[x].setSouth(newRoom);
                }
                if (levels[x].getMapY() - levels[newRoom].getMapY() == -1)
                {
                    levels[newRoom].setSouth(x);
                    levels[x].setNorth(newRoom);
                }
            }
            if (levels[x].getMapY() == levels[newRoom].getMapY())
            {
                if (levels[x].getMapX() - levels[newRoom].getMapX() == 1)
                {
                    levels[newRoom].setEast(x);
                    levels[x].setWest(newRoom);
                }
                if (levels[x].getMapX() - levels[newRoom].getMapX() == -1)
                {
                    levels[newRoom].setWest(x);
                    levels[x].setEast(newRoom);
                }
            }

        }
    }
}


void levelGenerator::goNorth()
{
    std::cout << &levels[0] << std::endl;
    currentRoom->setIsRoomLoaded(false);
    currentRoom->unload();
    if (this->levels[this->level_index].getNorth() ==  -1)
    {
        //creates a new Room
        this->tempRoom = Level(room_list.size());
        this->levels.push_back(this->tempRoom);
        //connect the old Rooms northern Door to the new Room and the new Rooms southern Door to the old one
        this->levels[level_index].setNorth(this->levels.size()-1);
        this->levels[this->levels.size()-1].setSouth(this->level_index);
        //set the correct Coordinates for the new Room
        this->levels[this->levels.size()-1].setMapX(this->levels[level_index].getMapX());
        this->levels[this->levels.size()-1].setMapY(this->levels[level_index].getMapY()+1);
        
        std::cout << "PreE" << std::endl; euclidifier(this->levels.size()-1); std::cout << "PostE" << std::endl;
    }

    this->level_index = this->levels[level_index].getNorth();
    //chooses the correct Room
    loadRoomSet();
    this->room_index = this->levels[this->level_index].getRoom();
    currentRoom = &room_list[room_index];
    currentRoom->setIsRoomLoaded(true);
    currentRoom->load();

    std::cout << "N[" << levels[level_index].getMapX() << "|" << levels[level_index].getMapY() << "] " << &levels[level_index] << std::endl;
    std::cout << "---North:" << levels[level_index].getNorth() << std::endl;
    std::cout << "---South:" << levels[level_index].getSouth() << std::endl;
    std::cout << "---East:" << levels[level_index].getEast() << std::endl;
    std::cout << "---West:" << levels[level_index].getWest() << std::endl;
}

void levelGenerator::goSouth()
{
    std::cout << &levels[0] << std::endl;
    currentRoom->setIsRoomLoaded(false);
    currentRoom->unload();
    if (this->levels[this->level_index].getSouth() ==  -1)
    {
        //creates a new Room
        this->tempRoom = Level(room_list.size());
        this->levels.push_back(this->tempRoom);
        //connect the old Rooms southern Door to the new Room and the new Rooms northern Door to the old one
        this->levels[level_index].setSouth(this->levels.size()-1);
        this->levels[this->levels.size()-1].setNorth(this->level_index);
        //set the correct Coordinates for the new Room
        this->levels[this->levels.size()-1].setMapX(this->levels[level_index].getMapX());
        this->levels[this->levels.size()-1].setMapY(this->levels[level_index].getMapY()-1);
        std::cout << "PreE" << std::endl; euclidifier(this->levels.size()-1); std::cout << "PostE" << std::endl;
    }

    this->level_index = this->levels[level_index].getSouth();
    //chooses the correct Room
    loadRoomSet();
    this->room_index = this->levels[this->level_index].getRoom();
    currentRoom = &room_list[room_index];
    currentRoom->setIsRoomLoaded(true);
    currentRoom->load();

    std::cout << "S[" << levels[level_index].getMapX() << "|" << levels[level_index].getMapY() << "] " << &levels[level_index] << std::endl;
    std::cout << "---North:" << levels[level_index].getNorth() << std::endl;
    std::cout << "---South:" << levels[level_index].getSouth() << std::endl;
    std::cout << "---East:" << levels[level_index].getEast() << std::endl;
    std::cout << "---West:" << levels[level_index].getWest() << std::endl;
}

void levelGenerator::goEast()
{
    std::cout << &levels[0] << std::endl;
    currentRoom->setIsRoomLoaded(false);
    currentRoom->unload();
    if (this->levels[this->level_index].getEast() ==  -1)
    {
        //creates a new Room
        this->tempRoom = Level(room_list.size());
        this->levels.push_back(this->tempRoom);
        //connect the old Rooms eastern Door to the new Room and the new Rooms westaaaaern Door to the old Room
        this->levels[level_index].setEast(this->levels.size()-1);
        this->levels[this->levels.size()-1].setWest(this->level_index);
        //set the correct Coordinates for the new Room
        this->levels[this->levels.size()-1].setMapX(this->levels[level_index].getMapX()+1);
        this->levels[this->levels.size()-1].setMapY(this->levels[level_index].getMapY());
        std::cout << "PreE" << std::endl; euclidifier(this->levels.size()-1); std::cout << "PostE" << std::endl;
    }

    this->level_index = this->levels[level_index].getEast();
    //chooses the correct Room
    loadRoomSet();
    this->room_index = this->levels[this->level_index].getRoom();
    currentRoom = &room_list[room_index];
    currentRoom->setIsRoomLoaded(true);
    currentRoom->load();

    std::cout << "E[" << levels[level_index].getMapX() << "|" << levels[level_index].getMapY() << "] " << &levels[level_index] << std::endl;
    std::cout << "---North:" << levels[level_index].getNorth() << std::endl;
    std::cout << "---South:" << levels[level_index].getSouth() << std::endl;
    std::cout << "---East:" << levels[level_index].getEast() << std::endl;
    std::cout << "---West:" << levels[level_index].getWest() << std::endl;
}
void levelGenerator::goWest()
{
    std::cout << &levels[0] << std::endl;
    currentRoom->setIsRoomLoaded(false);
    currentRoom->unload();
    if (this->levels[this->level_index].getWest() ==  -1)
    {
        //creates a new Room
        this->tempRoom = Level(room_list.size());
        this->levels.push_back(this->tempRoom);
        //connect the old Rooms western Door to the new Room and the new Rooms eastern Door to the old one
        this->levels[level_index].setWest(this->levels.size()-1);
        this->levels[this->levels.size()-1].setEast(this->level_index);
        //set the correct Coordinates for the new Room
        this->levels[this->levels.size()-1].setMapX(this->levels[level_index].getMapX()-1);
        this->levels[this->levels.size()-1].setMapY(this->levels[level_index].getMapY());
        std::cout << "PreE" << std::endl; euclidifier(this->levels.size()-1); std::cout << "PostE" << std::endl;
    }

    this->level_index = this->levels[level_index].getWest();
    //chooses the correct Room
    loadRoomSet();
    this->room_index = this->levels[this->level_index].getRoom();
    currentRoom = &room_list[room_index];
    currentRoom->setIsRoomLoaded(true);
    currentRoom->load();

    std::cout << "W[" << levels[level_index].getMapX() << "|" << levels[level_index].getMapY() << "] " << &levels[level_index] << std::endl;
    std::cout << "---North:" << levels[level_index].getNorth() << std::endl;
    std::cout << "---South:" << levels[level_index].getSouth() << std::endl;
    std::cout << "---East:" << levels[level_index].getEast() << std::endl;
    std::cout << "---West:" << levels[level_index].getWest() << std::endl;
}

void levelGenerator::loadRoom(bool load)
{
    if (load)
    {
        currentRoom->load();
        currentRoom->setIsRoomLoaded(true);
    }
    else
    {
        currentRoom->unload();
        currentRoom->setIsRoomLoaded(false);
    }
}

bool levelGenerator::isRoomLoaded()
{
    if (currentRoom->getIsRoomLoaded())
    {
        return true;
    }
    else
    {
        return false;
    }
}

void levelGenerator::loadRoomSet()
{
    switch (this->levels[this->level_index].getRoomSet())
    {
        case 0:
            this->room_list = readRoomData("../../assets/rooms/startroom.txt", m_WorldId);
            break;
        case 1:
            this->room_list = readRoomData("../../assets/rooms/roomlist.txt", m_WorldId);
            break;
        case 2:
            this->room_list = readRoomData("../../assets/rooms/endroom.txt", m_WorldId);
            break;
    }
}


Level levelGenerator::currentLevel()
{
    return levels[level_index];
}

void levelGenerator::render(sf::RenderWindow& window)
{
    currentRoom->render(window);
}
