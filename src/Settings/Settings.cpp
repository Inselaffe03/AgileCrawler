#include "Settings.h"

#include <fstream>
#include <sstream>

#include "SFML/Window/Keyboard.hpp"
#include "../InputHandler.h"

Settings& Settings::get()
{
    static Settings instance;
    return instance;
}

Settings::Settings()
{
    loadDefaults();
    load();
}

void Settings::bindKeys() const
{
    InputHandler::Instance()->bindKey(moveForwardKey);
    InputHandler::Instance()->bindKey(moveRightKey);
    InputHandler::Instance()->bindKey(moveLeftKey);
    InputHandler::Instance()->bindKey(moveBackwardKey);
    InputHandler::Instance()->bindKey(attackKey);
    InputHandler::Instance()->bindKey(inventoryKey);
    InputHandler::Instance()->bindKey(playerTraitsKey);
    InputHandler::Instance()->bindKey(hotbarHotkey1);
    InputHandler::Instance()->bindKey(hotbarHotkey2);
    InputHandler::Instance()->bindKey(hotbarHotkey3);
    InputHandler::Instance()->bindKey(hotbarHotkey4);
    InputHandler::Instance()->bindKey(hotbarHotkey5);
}


void Settings::loadDefaults()
{
    volAll = 100;
    volMusic = 100;
    volNPC = 100;
    volEffects = 100;
    difficulty = 2;
    fontSize = 1;
    loadDefaultKeys();
}

void Settings::loadDefaultKeys()
{
    moveForwardKey = static_cast<int>(sf::Keyboard::W);
    moveLeftKey = static_cast<int>(sf::Keyboard::A);
    moveBackwardKey = static_cast<int>(sf::Keyboard::S);
    moveRightKey = static_cast<int>(sf::Keyboard::D);
    attackKey = static_cast<int>(sf::Keyboard::Space);
    inventoryKey = static_cast<int>(sf::Keyboard::E);
    playerTraitsKey = static_cast<int>(sf::Keyboard::C);
    hotbarHotkey1 = static_cast<int>(sf::Keyboard::Num1);
    hotbarHotkey2 = static_cast<int>(sf::Keyboard::Num2);
    hotbarHotkey3 = static_cast<int>(sf::Keyboard::Num3);
    hotbarHotkey4 = static_cast<int>(sf::Keyboard::Num4);
    hotbarHotkey5 = static_cast<int>(sf::Keyboard::Num5);
}


void Settings::load()
{
    std::ifstream file(c_filePath);
    if (!file)
        return;

    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string key, eq, value;
        if (!(iss >> key >> eq >> value))
            continue;
        if (eq != "=")
            continue;

        if (key == "volAll") volAll = std::stof(value);
        else if (key == "volMusic") volMusic = std::stof(value);
        else if (key == "volNPC") volNPC = std::stof(value);
        else if (key == "volEffects") volEffects = std::stof(value);
        else if (key == "difficulty") difficulty = std::stoi(value);

        else if (key == "moveForwardKey") moveForwardKey = std::stoi(value);
        else if (key == "moveLeftKey") moveLeftKey = std::stoi(value);
        else if (key == "moveBackwardKey") moveBackwardKey = std::stoi(value);
        else if (key == "moveRightKey") moveRightKey = std::stoi(value);
        else if (key == "attackKey") attackKey = std::stoi(value);
        else if (key == "inventoryKey") inventoryKey = std::stoi(value);
        else if (key == "playerTraitsKey") playerTraitsKey = std::stoi(value);
        else if (key == "hotbarHotkey1") hotbarHotkey1 = std::stoi(value);
        else if (key == "hotbarHotkey2") hotbarHotkey2 = std::stoi(value);
        else if (key == "hotbarHotkey3") hotbarHotkey3 = std::stoi(value);
        else if (key == "hotbarHotkey4") hotbarHotkey4 = std::stoi(value);
        else if (key == "hotbarHotkey5") hotbarHotkey5 = std::stoi(value);
    }
}

void Settings::save() const
{
    std::ofstream file(c_filePath);

    file << "volAll = " << volAll << "\n";
    file << "volMusic = " << volMusic << "\n";
    file << "volNPC = " << volNPC << "\n";
    file << "volEffects = " << volEffects << "\n";
    file << "difficulty = " << difficulty << "\n";

    file << "moveForwardKey = " << moveForwardKey << "\n";
    file << "moveLeftKey = " << moveLeftKey << "\n";
    file << "moveBackwardKey = " << moveBackwardKey << "\n";
    file << "moveRightKey = " << moveRightKey << "\n";
    file << "attackKey = " << attackKey << "\n";
    file << "inventoryKey = " << inventoryKey << "\n";
    file << "playerTraitsKey = " << playerTraitsKey << "\n";
    file << "hotbarHotkey1 = " << hotbarHotkey1 << "\n";
    file << "hotbarHotkey2 = " << hotbarHotkey2 << "\n";
    file << "hotbarHotkey3 = " << hotbarHotkey3 << "\n";
    file << "hotbarHotkey4 = " << hotbarHotkey4 << "\n";
    file << "hotbarHotkey5 = " << hotbarHotkey5 << "\n";
}