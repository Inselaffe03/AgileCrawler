//
// Created by Michael Titze on 12.06.2025.
//

#include "levelGenerator.h"

#include <iostream>
#include <ostream>
#include <string>

levelGenerator::levelGenerator(b2WorldId worldId, int size): tempRoom(static_cast<int>(start_room_list.size()), 0), searchTarget(nullptr)
{
    this->size = size;
    this->m_WorldId = worldId;
    start_room_list = readRoomData("../../assets/rooms/startroom.txt", m_WorldId);
    standard_room_list = readRoomData("../../assets/rooms/roomlist.txt", m_WorldId);
    end_room_list = readRoomData("../../assets/rooms/endroom.txt", m_WorldId);
    shop_room_list = readRoomData("../../assets/rooms/shoproom.txt", m_WorldId);
    this->room_list = &start_room_list;
    this->tempRoom = Level(static_cast<int>(room_list->size()), 0);
    this->tempRoom.setRoomSet(0);
    this->tempRoom.setDepth(this->size);
    this->levels.push_back(tempRoom);
    this->levelsPointer.push_back(&levels[0]);
    this->level_index = 0;
    this->room_index = levels[0].getRoom();

    this->currentRoom = &(*room_list)[room_index];

    currentRoom->setIsRoomCleared(true);
    currentRoom->load();
    currentRoom->setIsRoomLoaded(true);

    generateRequiredRooms(std::rand() % 2,std::rand() % 2);

    std::cout << "[" << levels[level_index].getMapX() << "|" << levels[level_index].getMapY() << "]" << " : "  << this->levels[level_index].getDepth() << std::endl;
    std::cout << "---North:" << levels[level_index].isBlockadeNorth() << ":" << levels[level_index].getNorth() << std::endl;
    std::cout << "---South:" << levels[level_index].isBlockadeSouth() << ":" << levels[level_index].getSouth() << std::endl;
    std::cout << "---East:" << levels[level_index].isBlockadeEast() << ":" << levels[level_index].getEast() << std::endl;
    std::cout << "---West:" << levels[level_index].isBlockadeWest() << ":" << levels[level_index].getWest() << std::endl;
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

                    if (levels[newRoom].isBlockadeNorth() || levels[x].isBlockadeSouth())
                    {
                        levels[newRoom].blockadeNorth(true);
                        levels[x].blockadeSouth(true);
                    }
                }
                if (levels[x].getMapY() - levels[newRoom].getMapY() == -1)
                {
                    levels[newRoom].setSouth(x);
                    levels[x].setNorth(newRoom);

                    if (levels[newRoom].isBlockadeSouth() || levels[x].isBlockadeNorth())
                    {
                        levels[newRoom].blockadeSouth(true);
                        levels[x].blockadeNorth(true);
                    }
                }
            }
            if (levels[x].getMapY() == levels[newRoom].getMapY())
            {
                if (levels[x].getMapX() - levels[newRoom].getMapX() == 1)
                {
                    levels[newRoom].setEast(x);
                    levels[x].setWest(newRoom);

                    if (levels[newRoom].isBlockadeEast() || levels[x].isBlockadeWest())
                    {
                        levels[newRoom].blockadeEast(true);
                        levels[x].blockadeWest(true);
                    }
                }
                if (levels[x].getMapX() - levels[newRoom].getMapX() == -1)
                {
                    levels[newRoom].setWest(x);
                    levels[x].setEast(newRoom);

                    if (levels[newRoom].isBlockadeWest() || levels[x].isBlockadeEast())
                    {
                        levels[newRoom].blockadeWest(true);
                        levels[x].blockadeEast(true);
                    }
                }
            }

        }
    }
}

void levelGenerator::weightDistributor(int newRoom, int oldRoom)
{
    levels[oldRoom].setDepth(levels[oldRoom].getDepth() - 1);
    int freePassages = 0;
    if (levels[oldRoom].getNorth() == -1 || levels[oldRoom].isBlockadeNorth() == true)
    {
        freePassages += 1;
    }
    if (levels[oldRoom].getSouth() == -1 || levels[oldRoom].isBlockadeSouth() == true)
    {
        freePassages += 1;
    }
    if (levels[oldRoom].getEast() == -1 || levels[oldRoom].isBlockadeEast() == true)
    {
        freePassages += 1;
    }
    if (levels[oldRoom].getWest() == -1 || levels[oldRoom].isBlockadeWest() == true)
    {
        freePassages += 1;
    }



    if (freePassages == 1)
    {
        levels[newRoom].setDepth(levels[oldRoom].getDepth());
        levels[oldRoom].setDepth(0);
    }
    else if (freePassages >= 2 && levels[oldRoom].getDepth() == 0)
    {
        levels[newRoom].setDepth(std::rand() % 1);
        levels[oldRoom].setDepth(levels[oldRoom].getDepth() - levels[newRoom].getDepth());

    }
    else if (freePassages >= 2)
    {
        levels[newRoom].setDepth(std::rand() % levels[oldRoom].getDepth());
        levels[oldRoom].setDepth(levels[oldRoom].getDepth() - levels[newRoom].getDepth());
    }
    else{
        std::cout << "Illegal number of free passages: " << freePassages << std::endl;
    }

    if (levels[oldRoom].getDepth() == 0)
    {
        if (levels[oldRoom].getNorth() == -1)
        {
            levels[oldRoom].blockadeNorth(true);
        }
        if (levels[oldRoom].getSouth() == -1)
        {
            levels[oldRoom].blockadeSouth(true);
        }
        if (levels[oldRoom].getEast() == -1)
        {
            levels[oldRoom].blockadeEast(true);
        }
        if (levels[oldRoom].getWest() == -1)
        {
            levels[oldRoom].blockadeWest(true);
        }
    }
    if (levels[newRoom].getDepth() == 0)
    {
        if (levels[newRoom].getNorth() == -1)
        {
            levels[newRoom].blockadeNorth(true);
        }
        if (levels[newRoom].getSouth() == -1)
        {
            levels[newRoom].blockadeSouth(true);
        }
        if (levels[newRoom].getEast() == -1)
        {
            levels[newRoom].blockadeEast(true);
        }
        if (levels[newRoom].getWest() == -1)
        {
            levels[newRoom].blockadeWest(true);
        }
    }
}

void levelGenerator::goSpawn()
{
    currentRoom->setIsRoomLoaded(false);
    currentRoom->unload();

    this->level_index = 0;
    //chooses the correct Room
    loadRoomSet(this->levels[this->level_index]);
    this->room_index = this->levels[this->level_index].getRoom();
    this->currentRoom = &(*room_list)[room_index];;
    currentRoom->setIsRoomLoaded(true);
    currentRoom->load();

    std::cout << "S[" << levels[level_index].getMapX() << "|" << levels[level_index].getMapY() << "] " << this->size << ":" << this->levels[level_index].getDepth() << std::endl;
    std::cout << "---North:" << levels[level_index].isBlockadeNorth() << ":" << levels[level_index].getNorth() << std::endl;
    std::cout << "---South:" << levels[level_index].isBlockadeSouth() << ":" << levels[level_index].getSouth() << std::endl;
    std::cout << "---East:" << levels[level_index].isBlockadeEast() << ":" << levels[level_index].getEast() << std::endl;
    std::cout << "---West:" << levels[level_index].isBlockadeWest() << ":" << levels[level_index].getWest() << std::endl;
}

void levelGenerator::goShop()
{
    currentRoom->setIsRoomLoaded(false);
    currentRoom->unload();

    int shop_index {0};
    for (int i = 0; i < levels.size(); ++i)
    {
        if (this->levels[i].getRoomSet()==3)
        {
            shop_index = i;
            break;
        }
    }
    this->level_index = shop_index;
    //chooses the correct Room
    loadRoomSet(this->levels[this->level_index]);
    this->room_index = this->levels[this->level_index].getRoom();
    this->currentRoom = &(*room_list)[room_index];;
    currentRoom->setIsRoomLoaded(true);
    currentRoom->load();

    std::cout << "S[" << levels[level_index].getMapX() << "|" << levels[level_index].getMapY() << "] " << this->size << ":" << this->levels[level_index].getDepth() << std::endl;
    std::cout << "---North:" << levels[level_index].isBlockadeNorth() << ":" << levels[level_index].getNorth() << std::endl;
    std::cout << "---South:" << levels[level_index].isBlockadeSouth() << ":" << levels[level_index].getSouth() << std::endl;
    std::cout << "---East:" << levels[level_index].isBlockadeEast() << ":" << levels[level_index].getEast() << std::endl;
    std::cout << "---West:" << levels[level_index].isBlockadeWest() << ":" << levels[level_index].getWest() << std::endl;
}

void levelGenerator::goEnd()
{
    currentRoom->setIsRoomLoaded(false);
    currentRoom->unload();

    int end_index {0};
    for (int i = 0; i < levels.size(); ++i)
    {
        if (this->levels[i].getRoomSet()==2)
        {
            end_index = i;
            break;
        }
    }
    this->level_index = end_index;
    //chooses the correct Room
    loadRoomSet(this->levels[this->level_index]);
    this->room_index = this->levels[this->level_index].getRoom();
    this->currentRoom = &(*room_list)[room_index];;
    currentRoom->setIsRoomLoaded(true);
    currentRoom->load();

    std::cout << "S[" << levels[level_index].getMapX() << "|" << levels[level_index].getMapY() << "] " << this->size << ":" << this->levels[level_index].getDepth() << std::endl;
    std::cout << "---North:" << levels[level_index].isBlockadeNorth() << ":" << levels[level_index].getNorth() << std::endl;
    std::cout << "---South:" << levels[level_index].isBlockadeSouth() << ":" << levels[level_index].getSouth() << std::endl;
    std::cout << "---East:" << levels[level_index].isBlockadeEast() << ":" << levels[level_index].getEast() << std::endl;
    std::cout << "---West:" << levels[level_index].isBlockadeWest() << ":" << levels[level_index].getWest() << std::endl;
}

void levelGenerator::goNorth()
{
    if (levels[level_index].isBlockadeNorth() == false)
    {
        currentRoom->setIsRoomLoaded(false);
        currentRoom->unload();
        if (this->levels[this->level_index].getNorth() ==  -1)
        {
            //creates a new Room
            this->tempRoom = Level(room_list->size());
            loadRoomSet(this->tempRoom);
            this->tempRoom.rerollRoom(this->room_list->size());
            this->levels.push_back(this->tempRoom);

            //connect the old Rooms northern Door to the new Room and the new Rooms southern Door to the old one
            this->levels[level_index].setNorth(this->levels.size()-1);
            this->levels[this->levels.size()-1].setSouth(this->level_index);
            //set the correct Coordinates for the new Room
            this->levels[this->levels.size()-1].setMapX(this->levels[level_index].getMapX());
            this->levels[this->levels.size()-1].setMapY(this->levels[level_index].getMapY()+1);

            euclidifier(this->levels.size()-1);
            weightDistributor(this->levels.size()-1, this->level_index);
        }

        this->level_index = this->levels[level_index].getNorth();
        //chooses the correct Room
        loadRoomSet(this->levels[this->level_index]);
        this->room_index = this->levels[this->level_index].getRoom();
        this->currentRoom = &(*room_list)[room_index];
        currentRoom->setIsRoomLoaded(true);
        currentRoom->load();

        std::cout << "N[" << levels[level_index].getMapX() << "|" << levels[level_index].getMapY() << "] " << this->size << ":" << this->levels[level_index].getDepth() << std::endl;
        std::cout << "---North:" << levels[level_index].isBlockadeNorth() << ":" << levels[level_index].getNorth() << std::endl;
        std::cout << "---South:" << levels[level_index].isBlockadeSouth() << ":" << levels[level_index].getSouth() << std::endl;
        std::cout << "---East:" << levels[level_index].isBlockadeEast() << ":" << levels[level_index].getEast() << std::endl;
        std::cout << "---West:" << levels[level_index].isBlockadeWest() << ":" << levels[level_index].getWest() << std::endl;
    }
}

void levelGenerator::goSouth()
{
    if (levels[level_index].isBlockadeSouth() == false)
    {
        currentRoom->setIsRoomLoaded(false);
        currentRoom->unload();
        if (this->levels[this->level_index].getSouth() ==  -1)
        {
            //creates a new Room
            this->tempRoom = Level(room_list->size());
            loadRoomSet(this->tempRoom);
            this->tempRoom.rerollRoom(this->room_list->size());
            this->levels.push_back(this->tempRoom);

            //connect the old Rooms southern Door to the new Room and the new Rooms northern Door to the old one
            this->levels[level_index].setSouth(this->levels.size()-1);
            this->levels[this->levels.size()-1].setNorth(this->level_index);
            //set the correct Coordinates for the new Room
            this->levels[this->levels.size()-1].setMapX(this->levels[level_index].getMapX());
            this->levels[this->levels.size()-1].setMapY(this->levels[level_index].getMapY()-1);

            euclidifier(this->levels.size()-1);
            weightDistributor(this->levels.size()-1, this->level_index);
        }

        this->level_index = this->levels[level_index].getSouth();
        //chooses the correct Room
        loadRoomSet(this->levels[this->level_index]);
        this->room_index = this->levels[this->level_index].getRoom();
        this->currentRoom = &(*room_list)[room_index];
        currentRoom->setIsRoomLoaded(true);
        currentRoom->load();

        std::cout << "S[" << levels[level_index].getMapX() << "|" << levels[level_index].getMapY() << "] " << this->size << ":" << this->levels[level_index].getDepth() << std::endl;
        std::cout << "---North:" << levels[level_index].isBlockadeNorth() << ":" << levels[level_index].getNorth() << std::endl;
        std::cout << "---South:" << levels[level_index].isBlockadeSouth() << ":" << levels[level_index].getSouth() << std::endl;
        std::cout << "---East:" << levels[level_index].isBlockadeEast() << ":" << levels[level_index].getEast() << std::endl;
        std::cout << "---West:" << levels[level_index].isBlockadeWest() << ":" << levels[level_index].getWest() << std::endl;
    }
}

void levelGenerator::goEast()
{
    if (levels[level_index].isBlockadeEast() == false)
    {
        currentRoom->setIsRoomLoaded(false);
        currentRoom->unload();
        if (this->levels[this->level_index].getEast() ==  -1)
        {
            //creates a new Room
            this->tempRoom = Level(room_list->size());
            loadRoomSet(this->tempRoom);
            this->tempRoom.rerollRoom(this->room_list->size());
            this->levels.push_back(this->tempRoom);

            //connect the old Rooms eastern Door to the new Room and the new Rooms westaaaaern Door to the old Room
            this->levels[level_index].setEast(this->levels.size()-1);
            this->levels[this->levels.size()-1].setWest(this->level_index);
            //set the correct Coordinates for the new Room
            this->levels[this->levels.size()-1].setMapX(this->levels[level_index].getMapX()+1);
            this->levels[this->levels.size()-1].setMapY(this->levels[level_index].getMapY());

            euclidifier(this->levels.size()-1);
            weightDistributor(this->levels.size()-1, this->level_index);
        }

        this->level_index = this->levels[level_index].getEast();
        //chooses the correct Room
        loadRoomSet(this->levels[this->level_index]);
        this->room_index = this->levels[this->level_index].getRoom();
        this->currentRoom = &(*room_list)[room_index];
        currentRoom->setIsRoomLoaded(true);
        currentRoom->load();

        std::cout << "E[" << levels[level_index].getMapX() << "|" << levels[level_index].getMapY() << "] " << this->size << ":" << this->levels[level_index].getDepth() << std::endl;
        std::cout << "---North:" << levels[level_index].isBlockadeNorth() << ":" << levels[level_index].getNorth() << std::endl;
        std::cout << "---South:" << levels[level_index].isBlockadeSouth() << ":" << levels[level_index].getSouth() << std::endl;
        std::cout << "---East:" << levels[level_index].isBlockadeEast() << ":" << levels[level_index].getEast() << std::endl;
        std::cout << "---West:" << levels[level_index].isBlockadeWest() << ":" << levels[level_index].getWest() << std::endl;
    }
}
void levelGenerator::goWest()
{
    if (levels[level_index].isBlockadeWest() == false)
    {
        currentRoom->setIsRoomLoaded(false);
        currentRoom->unload();
        if (this->levels[this->level_index].getWest() ==  -1)
        {
            //creates a new Room
            this->tempRoom = Level(room_list->size());
            loadRoomSet(this->tempRoom);
            this->tempRoom.rerollRoom(this->room_list->size());
            this->levels.push_back(this->tempRoom);

            //connect the old Rooms western Door to the new Room and the new Rooms eastern Door to the old one
            this->levels[level_index].setWest(this->levels.size()-1);
            this->levels[this->levels.size()-1].setEast(this->level_index);
            //set the correct Coordinates for the new Room
            this->levels[this->levels.size()-1].setMapX(this->levels[level_index].getMapX()-1);
            this->levels[this->levels.size()-1].setMapY(this->levels[level_index].getMapY());

            euclidifier(this->levels.size()-1);
            weightDistributor(this->levels.size()-1, this->level_index);
        }

        this->level_index = this->levels[level_index].getWest();
        //chooses the correct Room
        loadRoomSet(this->levels[this->level_index]);
        this->room_index = this->levels[this->level_index].getRoom();
        this->currentRoom = &(*room_list)[room_index];;
        currentRoom->setIsRoomLoaded(true);
        currentRoom->load();

        std::cout << "W[" << levels[level_index].getMapX() << "|" << levels[level_index].getMapY() << "] " << this->size << ":" << this->levels[level_index].getDepth() << std::endl;
        std::cout << "---North:" << levels[level_index].isBlockadeNorth() << ":" << levels[level_index].getNorth() << std::endl;
        std::cout << "---South:" << levels[level_index].isBlockadeSouth() << ":" << levels[level_index].getSouth() << std::endl;
        std::cout << "---East:" << levels[level_index].isBlockadeEast() << ":" << levels[level_index].getEast() << std::endl;
        std::cout << "---West:" << levels[level_index].isBlockadeWest() << ":" << levels[level_index].getWest() << std::endl;
    }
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

void levelGenerator::loadRoomSet(Level level)
{
    switch (level.getRoomSet())
    {
        case 0:
            this->room_list = &start_room_list;
            break;
        case 1:
            this->room_list = &standard_room_list;
            break;
        case 2:
            this->room_list = &end_room_list;
            break;
        case 3:
            this->room_list = &shop_room_list;
            break;
    }
}


Level levelGenerator::currentLevel()
{
    return levels[level_index];
}

void levelGenerator::render(sf::RenderWindow& window)
{
    currentRoom->render(window, currentLevel());
}

void levelGenerator::generateRequiredRooms(int x, int y)
{

    for (int i = 0; i < this->size; i += 4)
    {
        if (std::rand() % 2 == 1)
        {
            if (y == 1)
            {
                this->goNorth();
            }
            else
            {
                this->goSouth();
            }
        }
        else
        {
            if (x == 1)
            {
                this->goEast();
            }
            else
            {
                this->goWest();
            }
        }
        this->levels[this->levels.size()-1].setDepth(this->size);
        this->levels[this->levels.size()-2].setDepth(std::rand() % 3 + 1);
    }
    this->levels[this->levels.size()-1].setDepth(std::rand() % 3 + 1);
    this->levels[this->levels.size()-1].setRoomSet(2);
    this->level_index = 0;
    this->levels[level_index].setRoomSet(0);
    loadRoomSet(levels[level_index]);
    this->room_index = this->levels[this->level_index].getRoom();
    currentRoom->setIsRoomLoaded(false);
    currentRoom->unload();
    this->currentRoom = &(*room_list)[room_index];;
    this->levels[this->level_index].setDepth(this->size);
    currentRoom->setIsRoomLoaded(true);
    currentRoom->load();

    for (int i = 0; i < this->size; i+=4)
    {
        if (std::rand() % 2 == 1)
        {
            if (y != 1)
            {
                this->goNorth();
            }
            else
            {
                this->goSouth();
            }
        }
        else
        {
            if (x != 1)
            {
                this->goEast();
            }
            else
            {
                this->goWest();
            }
        }
        this->levels[this->levels.size()-1].setDepth(std::rand() % 3 + 1);
    }
    this->levels[this->levels.size()-1].setDepth(std::rand() % 3 + 1);
    this->levels[this->levels.size()-1].setRoomSet(3);
    this->level_index = 0;
    this->levels[level_index].setRoomSet(0);
    loadRoomSet(levels[level_index]);
    this->room_index = this->levels[this->level_index].getRoom();
    currentRoom->setIsRoomLoaded(false);
    currentRoom->unload();
    this->currentRoom = &(*room_list)[room_index];
    this->levels[this->level_index].setDepth(this->size);
    currentRoom->setIsRoomLoaded(true);
    currentRoom->load();

    this->levels[this->level_index].setDepth(this->size/2);
}
