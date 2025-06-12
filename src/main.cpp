// main.cpp

/*includes*/
//c++
#include <iostream>

// libs
#include "imgui.h"
#include "imgui-SFML.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>
#include "SFML/Graphics/Sprite.hpp"
#include "box2d/box2d.h"

// custom
#include "collisionHandler.h"
#include "Constants.h"
#include "startmenu.h"
#include "Settings/SettingsMenu.h"
#include "InputHandler.h"
#include "Level.h"
#include "entities/movableEntities/Enemies/meleeEnemy.h"
#include "Room.h"
#include "entities/movableEntities/Projectile/Projectile.h"
#include "Inventory/PlayerInventory.h"
#include "Items/Item.h"
#include "Inventory/Inventory.h"
#include "Inventory/InventoryManager.h"
#include "Inventory/Slot.h"
#include "entities/staticEntities/Experience/Experience.h"
#include "entities/staticEntities/Experience/FadingText.h"
#include "Menus/DeathMenu.h"
#include "Menus/PauseMenu.h"
#include "entityHandler.h"

using namespace Entity;

/// Application states for main loop
enum class AppState
{
    Menu, Settings, Credits, Game, Exit, GameLoop
};





/**
 * @brief Entry point of the AgileCrawler application.
 * @return Exit status code (0 for success).
 */
int main()
{
    std::vector<std::unique_ptr<Projectile> > projectiles;

    bool arrowSpawned = false;
    int ArrowCooldown = 0;
    // Create SFML window and initialize ImGui-SFML
    sf::RenderWindow m_Window(
        sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
        "AgileCrawler"
    );
    m_Window.setFramerateLimit(FPS);
    ImGui::SFML::Init(m_Window);


    AppState m_State = AppState::Menu;

    // Main state machine loop
    while (m_State != AppState::Exit)
    {
        switch (m_State)
        {
            case AppState::Menu:
            {
                // Display Start Menu and capture choice
                StartMenu m_StartMenu(m_Window);
                const int m_Choice = m_StartMenu.run();

                // Map choices to states
                // 0=NewGame,1=LoadGame -> Game
                // 2=Settings -> Settings, 3=Credits -> Credits, else Exit
                if (m_Choice == 0)
                    m_State = AppState::Game;
                else if (m_Choice == 1)
                    m_State = AppState::Game; // Load game logic can be added later)
                else if (m_Choice == 2)
                    m_State = AppState::Settings;
                else if (m_Choice == 3)
                    m_State = AppState::Credits;
                else
                    m_State = AppState::Exit;
                break;
            }

            case AppState::Settings:
            {
                SettingsMenu m_SettingsMenu(m_Window);
                const int m_Choice = m_SettingsMenu.run();

                m_State = m_Choice == -1 ? AppState::Exit : AppState::Menu;
                break;
            }

            case AppState::Credits:
            {
                // Empty credits screen with back button
                bool b_Back = false;
                sf::Clock m_CreditsClock;

                while (m_Window.isOpen() && !b_Back)
                {
                    sf::Event m_Event {};
                    while (m_Window.pollEvent(m_Event))
                    {
                        ImGui::SFML::ProcessEvent(m_Event);
                        if (m_Event.type == sf::Event::Closed)
                        {
                            m_State = AppState::Exit;
                            m_Window.close();
                            b_Back = true;
                        }
                        if (m_Event.type == sf::Event::Resized)
                        {
                            sf::FloatRect visibleArea(0, 0, m_Event.size.width, m_Event.size.height);
                            m_Window.setView(sf::View(visibleArea));
                        }
                    }

                    ImGui::SFML::Update(m_Window, m_CreditsClock.restart());

                    constexpr float c_padding = 300.0f;
                    const sf::Vector2u c_winSize = m_Window.getSize();

                    ImGui::SetNextWindowPos(ImVec2(2*c_padding, c_padding), ImGuiCond_Always);
                    ImGui::SetNextWindowSize(
                        ImVec2(c_winSize.x - 4*c_padding, c_winSize.y - 2 * c_padding),
                        ImGuiCond_Always
                    );


                    // Render Credits UI
                    ImGui::Begin("Credits",
                                 nullptr,
                                 ImGuiWindowFlags_NoTitleBar |
                                 ImGuiWindowFlags_NoResize |
                                 ImGuiWindowFlags_AlwaysAutoResize |
                                 ImGuiWindowFlags_NoMove
                                 );
                    ImGui::TextColored(ImVec4(1.0f, 0.0f, 1.0f, 1.0f),"Agile Crawler");

                    ImGui::Spacing();
                    ImGui::Separator();
                    ImGui::Spacing();

                    ImGui::Text("Product Owner - Mark Triloff");
                    ImGui::Text("Scrum Master - Jason Buche");
                    ImGui::Text("Dev - Max Bergmann");
                    ImGui::Text("Dev - Christian Hohner");
                    ImGui::Text("Dev - Patrik Kallaba");
                    ImGui::Text("Dev - Malte Kiehn");
                    ImGui::Text("Dev - Lukas Lensinger");
                    ImGui::Text("Dev - Justus Sager");
                    ImGui::Text("Dev - Lukas Schlicher");
                    ImGui::Text("Dev - Michael Jerome Titze");

                    ImGui::Spacing();
                    ImGui::Separator();
                    ImGui::Spacing();
                    ImGui::Spacing();
                    ImGui::Spacing();
                    ImGui::Spacing();
                    ImGui::Spacing();
                    ImGui::Spacing();
                    ImGui::Spacing();
                    ImGui::Spacing();
                    ImGui::Text("                      ");
                    ImGui::SameLine();
                    if (ImGui::Button("<< Back"))
                        b_Back = true;
                    ImGui::SameLine();
                    ImGui::Text("                      ");
                    ImGui::End();
                    m_Window.clear();
                    ImGui::SFML::Render(m_Window);
                    m_Window.display();
                }
                // Return to menu if not exiting
                if (m_State != AppState::Exit)
                    m_State = AppState::Menu;
                break;
            }

            case AppState::GameLoop:
            {
            }

            case AppState::Game:
            {
                //==========================Initialization START==========================
                // Initialize Box2D world
                b2WorldDef worldDef = b2DefaultWorldDef();
                worldDef.gravity = b2Vec2 { 0, 0 };
                worldDef.enableSleep = false;
                b2WorldId m_WorldId { b2CreateWorld(&worldDef) };

                entityHandler::getInstance(m_WorldId);
                collisionHandler collisionHandler;
                //creating the default room
                Room room(m_WorldId);

                //Reading a list of rooms from a file and saving them in a vector
                std::vector<Room> room_list;
                room_list.push_back(room);
                writeRoomData(room_list[0], "../../assets/rooms/savedRooms.txt");

                //Choosing the current room
                Level tempRoom {static_cast<int>(room_list.size()),0};
                std::vector<Level> currentRoom {tempRoom};
                std::vector<Level*> currentRoomPointer {&currentRoom[0]};
                int level_index {0};
                Level* searchTarget;
                int room_index {currentRoom[0].getRoom()};

                // Selecting and loading the current room
                Room* currentRoomRoom {&room_list[room_index]};
                currentRoomRoom->setIsRoomCleared(true);
                currentRoomRoom->load();
                currentRoomRoom->setIsRoomLoaded(true);

                // Boolean value for handling multiple things after a room change
                bool roomWasChanged {false};

                // Calculate physics scaling
                const float m_WidthBox2D = WINDOW_WIDTH / PPM;
                const float m_HeightBox2D = WINDOW_HEIGHT / PPM;

                // Setup screen boundaries
                auto createBoundaries = [&]()
                {
                    b2BodyDef boundaryDef = b2DefaultBodyDef();
                    boundaryDef.position = b2Vec2 { 0.0f, 0.0f };
                    b2BodyId boundaryId = b2CreateBody(m_WorldId, &boundaryDef);

                    b2ShapeDef shapeDef = b2DefaultShapeDef();
                    shapeDef.material.friction = 0.3f;

                    std::array<b2Segment, 4> edges = {
                    b2Segment {
                    { 0, m_HeightBox2D },
                    { m_WidthBox2D, m_HeightBox2D }
                    },
                    b2Segment {
                    { 0, 0 },
                    { m_WidthBox2D, 0 }
                    },
                    b2Segment {
                    { 0, 0 },
                    { 0, m_HeightBox2D }
                    },
                    b2Segment {
                    { m_WidthBox2D, 0 },
                    { m_WidthBox2D, m_HeightBox2D }
                    }
                    };
                    for (auto& e: edges)
                    {
                        b2CreateSegmentShape(boundaryId, &shapeDef, &e);
                    }
                };
                createBoundaries();

                float timeStep = 1.0f / FPS;
                int subStepCount = 4;

                sf::Clock m_GameClock;

                // Key binds
                Settings::get().bindKeys();
                InputHandler::Instance()->bindKey(sf::Keyboard::Escape);

                // create a chestsa
                entityHandler::getInstance().createItemContainer(
                        CONTAINER_TYPE::CHEST, 10, 5,
                        {10, 10}
                );

                //creating a MovingItem a la manzke
                b2Vec2 playerPosition { currentRoomRoom->player_spawn };
                entityHandler::getInstance().createPlayer(playerPosition);

                //creating an Inventory
                Inventory hotbar(5, 5, INVENTORY_TYPES::HOTBAR);
                bool inventoryVisible = false;

                bool m_GamePaused { false };

                sf::Vector2i mousePosition;



                // Lade die Schriftart
                sf::Font font;
                if (!font.loadFromFile("../../assets/fonts/arial.ttf"))
                {
                    std::cerr << "Fehler beim Laden der Schriftart!" << std::endl;
                    return -1;
                }

                // Erstelle das Text-Objekt für die XP-Anzeige
                sf::Text xpText;
                xpText.setFont(font);
                xpText.setCharacterSize(24); // Textgröße
                xpText.setFillColor(sf::Color::White); // Textfarbe
                xpText.setPosition(10.f, 10.f); // Position in der oberen linken Ecke


                //==========================Game Initialization END==========================

                //==========================Game Input Handling START==========================
                while (m_Window.isOpen())
                {
                    auto player { entityHandler::getInstance().getPlayer() };

                    // Pause Menu Handling
                    if (m_GamePaused)
                    {
                        PauseMenu m_PauseMenu(m_Window);
                        const int m_Choice = m_PauseMenu.run();
                        if (m_Choice == 1)
                        {
                            m_GamePaused = false;
                        }
                        else if (m_Choice == 2)
                        {
                            SettingsMenu m_SettingsMenu(m_Window);
                            m_SettingsMenu.run();
                            continue;
                        }
                        else if (m_Choice == 3)
                        {
                            m_State = AppState::Menu;
                            break;
                        }
                        else if (m_Choice == -1)
                        {
                            m_State = AppState::Exit;
                            break;
                        }
                    }

                    float deltaTime { m_GameClock.restart().asSeconds() };
                    sf::Event event;

                    while (m_Window.pollEvent(event))
                    {
                        if (event.type == sf::Event::KeyPressed || event.type == sf::Event::KeyReleased)
                        {
                            if (event.key.code >= 0 && event.key.code < sf::Keyboard::KeyCount)
                            {
                                ImGui::SFML::ProcessEvent(event);
                            }
                        }
                        else
                        {
                            ImGui::SFML::ProcessEvent(event);
                        }

                        InputHandler::Instance()->updateReleases(event);

                        // close event
                        if (event.type == sf::Event::Closed)
                        {
                            m_State = AppState::Exit;
                            m_Window.close();
                        }
                    }


                    if (InputHandler::Instance()->keyPress(sf::Keyboard::Escape))
                        m_GamePaused = !m_GamePaused;

                    if (InputHandler::Instance()->keyPress(Settings::get().inventoryKey))
                    {
                        inventoryVisible = !inventoryVisible;
                    }

                    if (InputHandler::Instance()->keyPress(Settings::get().attackKey))
                    {
                        if (!arrowSpawned)
                        {
                            entityHandler::getInstance().createProjectile();
                            arrowSpawned = true;
                        }
                    }

                    // Up-Down Movement
                    if (InputHandler::Instance()->keyDown(Settings::get().moveForwardKey))
                    {
                        player->setLinearVelocity({ player->getLinearVelocity().x, -PLAYER_SPEED });
                    }
                    else if (InputHandler::Instance()->keyDown(Settings::get().moveBackwardKey))
                    {
                        player->setLinearVelocity({ player->getLinearVelocity().x, PLAYER_SPEED });
                    }
                    else
                    {
                        player->setLinearVelocity({ player->getLinearVelocity().x, 0 });
                    }
                    // Left-Right Movement
                    if (InputHandler::Instance()->keyDown(Settings::get().moveRightKey))
                    {
                        player->setLinearVelocity({ PLAYER_SPEED, player->getLinearVelocity().y });
                    }
                    else if (InputHandler::Instance()->keyDown(Settings::get().moveLeftKey))
                    {
                        player->setLinearVelocity({ -PLAYER_SPEED, player->getLinearVelocity().y });
                    }
                    else
                    {
                        player->setLinearVelocity({ 0, player->getLinearVelocity().y });
                    }

                    InputHandler::Instance()->update();

                    // Rotation
                    mousePosition = InputHandler::Instance()->getMousePosition(m_Window);
                //==========================Game Input Handling END==========================


                //==========================Game Calculations START============================

                    // Death Screen
                    if (player->getHp() <= 0)
                    {
                        DeathMenu m_DeathMenu(m_Window);
                        const int m_Choice = m_DeathMenu.run();

                        if (m_Choice == 1)
                            m_State = AppState::Menu;
                        else if (m_Choice == 2)
                            m_State = AppState::Game;
                        else if (m_Choice == -1)
                            m_State = AppState::Exit;
                        break;
                    }

                    ImGui::SFML::Update(m_Window, m_GameClock.restart());

                    ImGui::Begin("Hello, world!");
                    ImGui::Begin("Hello, world!", nullptr, ImGuiWindowFlags_None);

                    if (ImGui::Button("attack enemy"))
                    {
                        auto& enemies = entityHandler::getInstance().getEnemies();
                        if (!enemies.empty())
                        {
                            auto& enemy = enemies.front();
                            if (enemy->isSpawned())
                            {
                                enemy->setCurrentHp(enemy->getCurrentHp() - 20);
                                enemy->onHit(20);
                            }
                        }
                    }

                    if (ImGui::Button("attack player"))
                    {
                        player->damage(10);
                        std::cout << "Player HP: " << player->getHp() << std::endl;
                    }
                    if (ImGui::Button("Go North"))
                    {
                        std::cout << "N" << currentRoom[level_index].getDepth() << std::endl;
                        if (currentRoomRoom->getIsRoomLoaded())
                        {
                            room_index = currentRoom[level_index].getRoom();
                            currentRoomRoom->unload();
                            currentRoomRoom->setIsRoomLoaded(false);
                            if (currentRoom[level_index].getNorth() == nullptr)
                            {
                                if (currentRoom[level_index].getDepth() != 0)
                                {
                                    tempRoom = Level(room_list.size());
                                    currentRoom.push_back(tempRoom);
                                    currentRoomPointer.push_back(&currentRoom.back());
                                    currentRoom[level_index].setNorth(&currentRoom.back());
                                }

                                else
                                {
                                    currentRoom[level_index].blockadeNorth(true);
                                }
                            }

                            if (!currentRoom[level_index].isBlockadeNorth())
                            {
                                searchTarget = currentRoom[level_index].getNorth();
                                for (int i = 0; i < currentRoom.size(); ++i)
                                {
                                    if (currentRoom[i] == searchTarget)
                                    {
                                        level_index = i;
                                    }
                                }
                                for (int i = 0; i < currentRoom.size(); ++i)
                                {
                                    currentRoomPointer[i] = &currentRoom[i];
                                }
                                //w
                                currentRoom[level_index].euclidifier(currentRoomPointer);
                                room_index = currentRoom[level_index].getRoom();
                            }
                            std::cout << "Room: " << currentRoom[level_index].getRoom() << " X: " << currentRoom[level_index].getMapX() << ", Y: " << currentRoom[level_index].getMapY() << std::endl;
                        }
                        currentRoomRoom = &room_list[room_index];
                        currentRoomRoom->load();
                        currentRoomRoom->setIsRoomLoaded(true);
                        roomWasChanged = true;
                    }

                    if (ImGui::Button("Go West"))
                    {
                        std::cout << "W" << currentRoom[level_index].getDepth() << std::endl;
                        if (currentRoomRoom->getIsRoomLoaded())
                        {
                            room_index = currentRoom[level_index].getRoom();
                            currentRoomRoom->unload();
                            currentRoomRoom->setIsRoomLoaded(false);
                            if (currentRoom[level_index].getWest() == nullptr)
                            {
                                if (currentRoom[level_index].getDepth() != 0)
                                {
                                    tempRoom = Level(room_list.size());
                                    currentRoom.push_back(tempRoom);
                                    currentRoom[level_index].setWest(&currentRoom.back());
                                }
                                else
                                {
                                    currentRoom[level_index].blockadeWest(true);
                                }
                            }

                            if (!currentRoom[level_index].isBlockadeWest())
                            {
                                searchTarget = currentRoom[level_index].getWest();
                                for (int i = 0; i < currentRoom.size(); ++i)
                                {
                                    if (currentRoom[i] == searchTarget)
                                    {
                                        level_index = i;
                                    }
                                }
                                for (int i = 0; i < currentRoom.size(); ++i)
                                {
                                    currentRoomPointer[i] = &currentRoom[i];
                                }
                                currentRoom[level_index].euclidifier(currentRoomPointer);
                                room_index = currentRoom[level_index].getRoom();
                            }
                            std::cout << "Room: " << currentRoom[level_index].getRoom() << " X: " << currentRoom[level_index].getMapX() << ", Y: " << currentRoom[level_index].getMapY() <<std::endl;
                        }
                        currentRoomRoom = &room_list[room_index];
                        currentRoomRoom->load();
                        currentRoomRoom->setIsRoomLoaded(true);
                        roomWasChanged = true;
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Go East"))
                    {
                        std::cout << "E" << currentRoom[level_index].getDepth() << std::endl;
                        if (currentRoomRoom->getIsRoomLoaded())
                        {
                            room_index = currentRoom[level_index].getRoom();
                            currentRoomRoom->unload();
                            currentRoomRoom->setIsRoomLoaded(false);
                            if (currentRoom[level_index].getEast() == nullptr)
                            {
                                if (currentRoom[level_index].getDepth() != 0)
                                {
                                    tempRoom = Level(room_list.size());
                                    currentRoom.push_back(tempRoom);
                                    currentRoom[level_index].setEast(&currentRoom.back());
                                }
                                else
                                {
                                    currentRoom[level_index].blockadeEast(true);
                                }
                            }

                            if (!currentRoom[level_index].isBlockadeEast())
                            {
                                searchTarget = currentRoom[level_index].getEast();
                                for (int i = 0; i < currentRoom.size(); ++i)
                                {
                                    if (currentRoom[i] == searchTarget)
                                    {
                                        level_index = i;
                                    }
                                }
                                for (int i = 0; i < currentRoom.size(); ++i)
                                {
                                    currentRoomPointer[i] = &currentRoom[i];
                                }
                                currentRoom[level_index].euclidifier(currentRoomPointer);
                                room_index = currentRoom[level_index].getRoom();
                            }
                            std::cout << "Room: " << currentRoom[level_index].getRoom() << " X: " << currentRoom[level_index].getMapX() << ", Y: " << currentRoom[level_index].getMapY() << std::endl;

                        }
                        currentRoomRoom = &room_list[room_index];
                        currentRoomRoom->load();
                        currentRoomRoom->setIsRoomLoaded(true);
                        roomWasChanged = true;
                    }

                    if (ImGui::Button("Go South"))
                    {
                        std::cout << "S" << currentRoom[level_index].getDepth() << std::endl;
                        if (currentRoomRoom->getIsRoomLoaded())
                        {
                            room_index = currentRoom[level_index].getRoom();
                            currentRoomRoom->unload();
                            currentRoomRoom->setIsRoomLoaded(false);
                            if (currentRoom[level_index].getSouth() == nullptr)
                            {
                                if (currentRoom[level_index].getDepth() != 0)
                                {
                                    tempRoom = Level(room_list.size());
                                    currentRoom.push_back(tempRoom);
                                    currentRoom[level_index].setSouth(&currentRoom.back());
                                }
                                else
                                {
                                    currentRoom[level_index].blockadeSouth(true);
                                }
                            }

                            if (!currentRoom[level_index].isBlockadeSouth())
                            {
                                searchTarget = currentRoom[level_index].getSouth();
                                for (int i = 0; i < currentRoom.size(); ++i)
                                {
                                    if (currentRoom[i] == searchTarget)
                                    {
                                        level_index = i;
                                    }
                                }
                                for (int i = 0; i < currentRoom.size(); ++i)
                                {
                                    currentRoomPointer[i] = &currentRoom[i];
                                }
                                currentRoom[level_index].euclidifier(currentRoomPointer);
                                room_index = currentRoom[level_index].getRoom();
                            }
                            std::cout << "Room: " << currentRoom[level_index].getRoom() << " X: " << currentRoom[level_index].getMapX() << ", Y: " << currentRoom[level_index].getMapY() << std::endl;
                        }
                        currentRoomRoom = &room_list[room_index];
                        currentRoomRoom->load();
                        currentRoomRoom->setIsRoomLoaded(true);
                        roomWasChanged = true;
                    }

                    // Update loop
                    entityHandler::getInstance().updateEntities(deltaTime);

                    // update player rotation
                    b2Vec2 relativePos {
                        static_cast<float>(mousePosition.x) - player->getPosition().x * PPM,
                        static_cast<float>(mousePosition.y) - player->getPosition().y * PPM
                        };
                    float rotation = atan2(relativePos.y, relativePos.x);
                    player->setRotation(b2MakeRot(rotation - PI / 2));

                    // Beispiel-XP des Spielers (normalerweise kommt dies aus der Player-Klasse)
                    int playerXP = entityHandler::getInstance().getPlayer()->getExp();

                    // Im Spiel-Loop, direkt nach m_Window.clear():
                    xpText.setString("XP: " + std::to_string(playerXP));

                    if (ArrowCooldown > FPS * 1.5f)
                    {
                        arrowSpawned = false;
                        ArrowCooldown = 0;
                    }else{
                        ArrowCooldown++;
                    }
                    //handle collisions
                    collisionHandler.handleCollision(m_WorldId);

                    //check player distance to doors in the room for transition
                    if (currentRoomRoom->getIsRoomCleared() && currentRoomRoom->getIsRoomLoaded())
                    {
                        int change_cooldown {0};
                        if (change_cooldown > 0)
                            change_cooldown--;
                        else
                        {
                            float distanceToDoor {CHEST_OPEN_DISTANCE/2};
                            for (int i {0}; i<currentRoomRoom->door_positions.size(); i++)
                            {
                                if (b2Distance(player->getPosition(), currentRoomRoom->door_positions[i]) <= distanceToDoor)
                                {
                                    //cleanup the current Room
                                    if (!currentRoomRoom->traders_in_room.empty())
                                    {
                                        for (int trade {0}; trade<currentRoomRoom->traders_in_room.size(); trade++)
                                        {
                                            currentRoomRoom->traders_in_room[trade]->Despawn();
                                        }
                                    }
                                    if (!currentRoomRoom->trainers_in_room.empty())
                                    {
                                        for (int train {0}; train<currentRoomRoom->trainers_in_room.size(); train++)
                                        {
                                            currentRoomRoom->trainers_in_room[train]->Despawn();
                                        }
                                    }
                                    if (!currentRoomRoom->chests_in_room.empty())
                                    {
                                        for (int c {0}; c<currentRoomRoom->chests_in_room.size(); c++)
                                        {
                                            currentRoomRoom->chests_in_room[c]->Despawn();
                                        }
                                    }
                                    //since there are only 4 possible positions for doors, there are only 4 possible results for the direction key
                                    int int_door_x {static_cast<int>(currentRoomRoom->door_positions[i].x)};
                                    int int_door_y {static_cast<int>(currentRoomRoom->door_positions[i].y)};
                                    int direction_key {int_door_x + int_door_y};

                                    switch (direction_key)
                                    {
                                        case (30): //North
                                            std::cout << "North transition triggered." << std::endl;
                                        ImGui::Button("Go North"); // simulate press
                                        break;
                                        case (25): //West
                                            std::cout << "West transition triggered." << std::endl;
                                        ImGui::Button("Go West");
                                        break;
                                        case (57): //East
                                            std::cout << "Eeast transition triggered." << std::endl;
                                        ImGui::Button("Go East");
                                        break;
                                        case (51):
                                            std::cout << "South transition triggered." << std::endl;
                                        ImGui::Button("Go South");
                                        break;
                                    }

                                    //updating player position
                                    player->setPosition(currentRoomRoom->player_spawn);

                                    //set to true to handle spawns later on
                                    roomWasChanged = true;

                                    //setting the cooldown so that the player isn't continuously teleported between rooms
                                    change_cooldown = 300;

                                    //stopping the for-loop as soon as a door has been triggered
                                    break;
                                }
                            }
                        }
                    }

                    //handle events for properly loading a new room
                    if (roomWasChanged) {
                        b2Vec2 temp_spawnPosition {0};

                        if (!currentRoomRoom->getIsRoomCleared()) {
                            for (int e {0}; e<currentRoomRoom->getNumberOfEnemySpawns(); e++)
                            {
                                temp_spawnPosition = currentRoomRoom->enemy_spawns[e];
                                entityHandler::getInstance().createEnemy(temp_spawnPosition, {Item(Items::GreenStaff)}, {1});
                            }
                        }

                        if (currentRoomRoom->traders_in_room.empty())
                        {
                            for (int trade {0}; trade<currentRoomRoom->getNumberOfTraderSpawns(); trade++)
                            {
                                temp_spawnPosition = currentRoomRoom->trader_spawns[trade];
                                entityHandler::getInstance().createItemNPC(temp_spawnPosition, "Gregor");
                                auto& neutralNPC {entityHandler::getInstance().getNPCs()};
                                Entity::itemNPC* newNPC {static_cast<Entity::itemNPC*>(neutralNPC.back().get())};
                                currentRoomRoom->traders_in_room.push_back(newNPC);
                            }
                        }

                        if (currentRoomRoom->trainers_in_room.empty())
                        {
                            for (int train {0}; train<currentRoomRoom->getNumberOfTraderSpawns(); train++)
                            {
                                temp_spawnPosition = currentRoomRoom->trader_spawns[train];
                                entityHandler::getInstance().createExpNPC(temp_spawnPosition, "Achilles");
                                auto& neutralNPC {entityHandler::getInstance().getNPCs()};
                                Entity::experienceNPC* newNPC {static_cast<Entity::experienceNPC*>(neutralNPC.back().get())};
                                currentRoomRoom->trainers_in_room.push_back(newNPC);
                            }
                        }

                        if (currentRoomRoom->chests_in_room.empty())
                        {
                            for (int c {0}; c<currentRoomRoom->getNumberOfChestSpawns(); c++)
                            {
                                temp_spawnPosition = currentRoomRoom->chest_spawns[c];
                                entityHandler::getInstance().createItemContainer(
                                    CONTAINER_TYPE::CHEST, 10, 5, temp_spawnPosition
                                );
                                auto& containers {entityHandler::getInstance().getItemContainer()};
                                Entity::ItemContainer* newChest {containers.back().get()};
                                currentRoomRoom->chests_in_room.push_back(newChest);
                            }
                        }
                        else
                        {
                            for (int c {0}; c<currentRoomRoom->chests_in_room.size(); c++)
                            {
                                currentRoomRoom->chests_in_room[c]->Spawn(m_WorldId, currentRoomRoom->chest_spawns[c], 2);
                            }
                        }

                        roomWasChanged = false;
                    }

                    if (entityHandler::getInstance().getEnemies().empty())
                    {
                        currentRoomRoom->setIsRoomCleared(true);
                    }

                //==========================Game Calculations END============================


                //==========================Game Rendering START===============================


                    // render loop
                    m_Window.setView(m_Window.getDefaultView());
                    m_Window.clear();

                    if (currentRoomRoom->getIsRoomLoaded())
                    {
                        //Render the room with the offset to center it on screen
                        currentRoomRoom->render(m_Window);
                    }

                    entityHandler::getInstance().render(m_Window);

                    if (inventoryVisible) //Draw all open inventories
                    {
                        InventoryManager::drawAllOpenInventories(m_Window, event, WINDOW_HEIGHT, WINDOW_WIDTH);
                    }
                    else //Hotbar is always visible
                    {
                        hotbar.drawSlots(m_Window, event, WINDOW_HEIGHT, WINDOW_WIDTH);
                        hotbar.drawItems(m_Window, event, WINDOW_HEIGHT, WINDOW_WIDTH);
                    }

                //==========================Game Rendering END===============================

                //==========================GUI Rendering START===============================

                    ImGui::End();
                    ImGui::End();

                    m_Window.draw(xpText);

                //==========================GUI Rendering END===============================
                //==========================Game Cleanup START================================


                    //remove dead entities
                    entityHandler::getInstance().removeEnemies();
                    entityHandler::getInstance().removeProjectiles();

                    //render imgui
                    ImGui::SFML::Render(m_Window);
                    //display everything
                    m_Window.display();
                    //simulate physics
                    b2World_Step(m_WorldId, timeStep, subStepCount);
                }

                //ending the program, destructing all objects
                //destroying the created world
                if (currentRoomRoom->getIsRoomLoaded())
                {
                    currentRoomRoom->unload();
                }

                entityHandler::destroyInstance();
                b2DestroyWorld(m_WorldId);
                break;

                //==========================Game Cleanup END================================
            }
            default:
                break;
        }
    }

    // Shutdown ImGui-SFML
    ImGui::SFML::Shutdown();
}
