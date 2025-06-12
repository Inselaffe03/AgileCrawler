//
// Created by Michael Titze on 12.06.2025.
//

#include "levelGenerator.h"

#include <iostream>
#include <ostream>
#include <string>

levelGenerator::levelGenerator(b2WorldId worldId): tempRoom(static_cast<int>(room_list.size()), 0), searchTarget(nullptr)
{
    this->m_WorldId = worldId;
    this->room_list = readRoomData("../../assets/rooms/roomlist.txt", worldId);
    this->tempRoom = Level(static_cast<int>(room_list.size()), 0);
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

void levelGenerator::goNorth()
{
    currentRoom->setIsRoomLoaded(false);
    currentRoom->unload();
    if (this->levels[this->level_index].getNorth() == nullptr)
    {
        if (this->levels[this->level_index].getDepth() != 0)
        {
            this->tempRoom = Level(room_list.size());
            this->levels.push_back(this->tempRoom);
            this->levelsPointer.push_back(&this->levels.back());
            this->levels[level_index].setNorth(&this->levels.back());
        }

        else
        {
            //currentRoom[level_index].blockadeNorth(true);
        }
    }

    if (!this->levels[level_index].isBlockadeNorth())
    {
        this->searchTarget = this->levels[level_index].getNorth();
        for (int i = 0; i < this->levels.size(); ++i)
        {
            if (this->levels[i] == searchTarget)
            {
                this->level_index = i;
            }
        }
        for (int i = 0; i < this->levels.size(); ++i)
        {
            this->levelsPointer[i] = &this->levels[i];
        }
        this->levels[this->level_index].euclidifier(this->levelsPointer);
        this->room_index = this->levels[this->level_index].getRoom();
        currentRoom = &room_list[room_index];
    }
    currentRoom->setIsRoomLoaded(true);
    currentRoom->load();

    std::cout << "N[" << levels[level_index].getMapX() << "|" << levels[level_index].getMapY() << "] " << &levels[level_index] << std::endl;
    std::cout << "---North:" << levels[level_index].getNorth() << std::endl;
    std::cout << "---South:" << levels[level_index].getSouth() << std::endl;
    std::cout << "---East:" << levels[level_index].getEast() << std::endl;
    std::cout << "---West:" << levels[level_index].getWest() << std::endl;
}
void levelGenerator::goEast()
{
    currentRoom->setIsRoomLoaded(false);
    currentRoom->unload();
    if (this->levels[this->level_index].getEast() == nullptr)
    {
        if (this->levels[this->level_index].getDepth() != 0)
        {
            this->tempRoom = Level(room_list.size());
            this->levels.push_back(this->tempRoom);
            this->levelsPointer.push_back(&this->levels.back());
            this->levels[level_index].setEast(&this->levels.back());
        }

        else
        {
            //currentRoom[level_index].blockadeEast(true);
        }
    }

    if (!this->levels[level_index].isBlockadeEast())
    {
        this->searchTarget = this->levels[level_index].getEast();
        for (int i = 0; i < this->levels.size(); ++i)
        {
            if (this->levels[i] == searchTarget)
            {
                this->level_index = i;
            }
        }
        for (int i = 0; i < this->levels.size(); ++i)
        {
            this->levelsPointer[i] = &this->levels[i];
        }
        this->levels[this->level_index].euclidifier(this->levelsPointer);
        this->room_index = this->levels[this->level_index].getRoom();
        currentRoom = &room_list[room_index];
    }
    currentRoom->setIsRoomLoaded(true);
    currentRoom->load();

    std::cout << "E[" << levels[level_index].getMapX() << "|" << levels[level_index].getMapY() << "] " << &levels[level_index] << std::endl;
    std::cout << "---North:" << levels[level_index].getNorth() << std::endl;
    std::cout << "---South:" << levels[level_index].getSouth() << std::endl;
    std::cout << "---East:" << levels[level_index].getEast() << std::endl;
    std::cout << "---West:" << levels[level_index].getWest() << std::endl;
}
void levelGenerator::goSouth()
{
    currentRoom->setIsRoomLoaded(false);
    currentRoom->unload();
    if (this->levels[this->level_index].getSouth() == nullptr)
    {
        if (this->levels[this->level_index].getDepth() != 0)
        {
            this->tempRoom = Level(room_list.size());
            this->levels.push_back(this->tempRoom);
            this->levelsPointer.push_back(&this->levels.back());
            this->levels[level_index].setSouth(&this->levels.back());
        }

        else
        {
            //currentRoom[level_index].blockadeSouth(true);
        }
    }

    if (!this->levels[level_index].isBlockadeSouth())
    {
        this->searchTarget = this->levels[level_index].getSouth();
        for (int i = 0; i < this->levels.size(); ++i)
        {
            if (this->levels[i] == searchTarget)
            {
                this->level_index = i;
            }
        }
        for (int i = 0; i < this->levels.size(); ++i)
        {
            this->levelsPointer[i] = &this->levels[i];
        }
        this->levels[this->level_index].euclidifier(this->levelsPointer);
        this->room_index = this->levels[this->level_index].getRoom();
        currentRoom = &room_list[room_index];
    }
    currentRoom->setIsRoomLoaded(true);
    currentRoom->load();

    std::cout << "S[" << levels[level_index].getMapX() << "|" << levels[level_index].getMapY() << "] " << &levels[level_index] << std::endl;
    std::cout << "---North:" << levels[level_index].getNorth() << std::endl;
    std::cout << "---South:" << levels[level_index].getSouth() << std::endl;
    std::cout << "---East:" << levels[level_index].getEast() << std::endl;
    std::cout << "---West:" << levels[level_index].getWest() << std::endl;
}
void levelGenerator::goWest()
{
    currentRoom->setIsRoomLoaded(false);
    currentRoom->unload();
    if (this->levels[this->level_index].getWest() == nullptr)
    {
        if (this->levels[this->level_index].getDepth() != 0)
        {
            this->tempRoom = Level(room_list.size());
            this->levels.push_back(this->tempRoom);
            this->levelsPointer.push_back(&this->levels.back());
            this->levels[level_index].setWest(&this->levels.back());
        }

        else
        {
            //currentRoom[level_index].blockadeWest(true);
        }
    }

    if (!this->levels[level_index].isBlockadeWest())
    {
        this->searchTarget = this->levels[level_index].getWest();
        for (int i = 0; i < this->levels.size(); ++i)
        {
            if (this->levels[i] == searchTarget)
            {
                this->level_index = i;
            }
        }
        for (int i = 0; i < this->levels.size(); ++i)
        {
            this->levelsPointer[i] = &this->levels[i];
        }
        this->levels[this->level_index].euclidifier(this->levelsPointer);
        this->room_index = this->levels[this->level_index].getRoom();
        currentRoom = &room_list[room_index];
    }
    currentRoom->setIsRoomLoaded(true);
    currentRoom->load();

    std::cout << "N[" << levels[level_index].getMapX() << "|" << levels[level_index].getMapY() << "] " << &levels[level_index] << std::endl;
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
    if (currentRoom()->getIsRoomLoaded())
    {
        return true;
    }
    else
    {
        return false;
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
