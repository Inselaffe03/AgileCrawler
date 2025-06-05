// main.cpp

/*includes*/
//c++
#include <iostream>

//imgui-SFML integration
#include "imgui.h"
#include "imgui-SFML.h"

// SFML for rendering and window management
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>

// Box2D physics engine
#include "SFML/Graphics/Sprite.hpp"

//box2d
#include "box2d/box2d.h"

//custom
#include "entities/movableEntities/Player.h"
#include "Constants.h"
#include "startmenu.h"
#include "Settings/SettingsMenu.h"
#include "InputHandler.h"
#include "Level.h"
#include "entities/movableEntities/Enemies/meleeEnemy.h"
#include "Room.h"
#include "Inventory/PlayerInventory.h"
#include "Items/Item.h"
#include "Inventory/Inventory.h"
#include "Inventory/Slot.h"
#include "Items/ExampleItem.h"


/// Application states for main loop
enum class AppState
{
    Menu, Settings, Credits, Game, Exit
};

/**
 * @brief Entry point of the AgileCrawler application.
 * @return Exit status code (0 for success).
 */
int main()
{
    std::vector<Experience> experiences;
    // Create SFML window and initialize ImGui-SFML
    sf::RenderWindow m_Window(
        sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
        "AgileCrawler", sf::Style::Close
    );
    m_Window.setFramerateLimit(FPS);
    ImGui::SFML::Init(m_Window);

    // Assets Loading for Background

    sf::Texture backgroundTexture;
    sf::Texture foreroundTexture;

    if (!backgroundTexture.loadFromFile("../../assets/Background.jpg"))
    {
        std::cerr << "Fehler beim Laden des Hintergrundbildes!" << std::endl;
    }
    if (!foreroundTexture.loadFromFile("../../assets/Wall_Background.png"))
    {
        std::cerr << "Fehler beim Laden des Vordergrundbildes!" << std::endl;
    }

    sf::Sprite backgroundSprite;
    sf::Sprite foregroundSprite;
    backgroundSprite.setTexture(backgroundTexture);
    foregroundSprite.setTexture(foreroundTexture);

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
                if (m_Choice == 0 || m_Choice == 1)
                    m_State = AppState::Game;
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
                    sf::Event m_Event{};
                    while (m_Window.pollEvent(m_Event))
                    {
                        ImGui::SFML::ProcessEvent(m_Event);
                        if (m_Event.type == sf::Event::Closed)
                        {
                            m_State = AppState::Exit;
                            m_Window.close();
                            b_Back = true;
                        }
                    }

                    ImGui::SFML::Update(m_Window, m_CreditsClock.restart());

                    // Render Credits UI
                    ImGui::Begin("Credits",
                                 nullptr,
                                 ImGuiWindowFlags_NoTitleBar |
                                 ImGuiWindowFlags_NoResize |
                                 ImGuiWindowFlags_AlwaysAutoResize);
                    if (ImGui::Button("<< Back"))
                        b_Back = true;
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

        case AppState::Game:
            {
                // Initialize Box2D world
                b2WorldDef worldDef = b2DefaultWorldDef();
                worldDef.gravity = b2Vec2{0, 0};
                worldDef.enableSleep = false;
                b2WorldId m_WorldId{b2CreateWorld(&worldDef)};

                //creating the default room
                Room room(m_WorldId);
                //calculate offset to center the room later
                int offsetX{(WINDOW_WIDTH - room.room_width * room.tile_size) / 2};
                int offsetY{(WINDOW_HEIGHT - room.room_height * room.tile_size) / 2};

                //creating custom room
                int layout[ROOM_HEIGHT][ROOM_WIDTH] = {
                    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
                    {1, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 1},
                    {1, 3, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 3, 1},
                    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                    {1, 0, 4, 0, 0, 3, 3, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 3, 0, 0, 4, 0, 1},
                    {1, 0, 0, 0, 3, 3, 3, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 1},
                    {1, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 1},
                    {1, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                    {1, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 1},
                    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                    {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2},
                    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                    {1, 3, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 3, 1},
                    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 1},
                    {1, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 4, 0, 1},
                    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 1},
                    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 1},
                    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                    {1, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 1},
                    {1, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 1},
                    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
                };
                Room customRoom{m_WorldId, layout};

                //Reading a list of rooms from a file and saving them in a vector
                std::vector<Room> room_list = readRoomData("../../assets/rooms/roomlist.txt", m_WorldId);

                //Choosing the current room
                Level tempRoom {static_cast<int>(room_list.size()),0};
                std::vector<Level> currentRoom {tempRoom};
                Level* level_index {&currentRoom[0]};
                int room_index {currentRoom[0].getRoom()};
                currentRoom.push_back(tempRoom);
                currentRoom.push_back(tempRoom);
                currentRoom.push_back(tempRoom);
                currentRoom[0].setNorth(&currentRoom[1]);
                currentRoom[1].setNorth(&currentRoom[2]);
                currentRoom[1].setEast(&currentRoom[3]);
                currentRoom[0].blockadeSouth(true);
                currentRoom[0].blockadeWest(true);
                currentRoom[1].blockadeWest(true);
                currentRoom[2].blockadeWest(true);
                currentRoom[2].blockadeNorth(true);
                currentRoom[3].blockadeEast(true);


                // Calculate physics scaling
                const float m_WidthBox2D = WINDOW_WIDTH / PPM;
                const float m_HeightBox2D = WINDOW_HEIGHT / PPM;

                // Setup screen boundaries
                auto createBoundaries = [&]()
                {
                    b2BodyDef boundaryDef = b2DefaultBodyDef();
                    boundaryDef.position = b2Vec2{0.0f, 0.0f};
                    b2BodyId boundaryId = b2CreateBody(m_WorldId, &boundaryDef);

                    b2ShapeDef shapeDef = b2DefaultShapeDef();
                    shapeDef.material.friction = 0.3f;

                    std::array<b2Segment, 4> edges = {
                        b2Segment{
                            {0, m_HeightBox2D},
                            {m_WidthBox2D, m_HeightBox2D}
                        },
                        b2Segment{
                            {0, 0},
                            {m_WidthBox2D, 0}
                        },
                        b2Segment{
                            {0, 0},
                            {0, m_HeightBox2D}
                        },
                        b2Segment{
                            {m_WidthBox2D, 0},
                            {m_WidthBox2D, m_HeightBox2D}
                        }
                    };
                    for (auto& e : edges)
                    {
                        b2CreateSegmentShape(boundaryId, &shapeDef, &e);
                    }
                };
                createBoundaries();

                float timeStep = 1.0f / FPS;
                int subStepCount = 4;

                sf::Clock m_GameClock;

                // Key binds
                InputHandler::Instance()->bindKey(Settings::get().moveForwardKey);
                InputHandler::Instance()->bindKey(Settings::get().moveRightKey);
                InputHandler::Instance()->bindKey(Settings::get().moveLeftKey);
                InputHandler::Instance()->bindKey(Settings::get().moveBackwardKey);

                //creating a MovingItem a la manzke
                Player player = Player(100, 100, 0);
                player.Spawn(m_WorldId, room_list[room_index].player_spawn);

                meleeEnemy meleeEnemy{"../../assets/testsprite_player.png", 0, 0, 82, 34, 1.5f, 10, 100, 100};
                meleeEnemy.Spawn(m_WorldId, {rand() % 640 / 30.0f, rand() % 480 / 30.0f});

                //creating an Inventory
                PlayerInventory inventory(10, 5);
                bool inventoryVisible = false;

                //Test Item for the inventory
                ExampleItem item1 {1, "item1"};
                ExampleItem item2 {1, "item2"};
                ExampleItem item3 {1, "item3"};
                inventory.getSlot(0).setItem(item1);
                inventory.getSlot(0).setAmount(1);
                inventory.getSlot(1).setItem(item2);
                inventory.getSlot(1).setAmount(2);
                inventory.getSlot(2).setItem(item3);
                inventory.getSlot(2).setAmount(3);


                sf::Vector2i mousePosition;

                while (m_Window.isOpen())
                {
                    sf::Event event;

                    ImGui::SFML::ProcessEvent(event);

                    while (m_Window.pollEvent(event))
                    {
                        InputHandler::Instance()->updateReleases(event);

                        // close event
                        if (event.type == sf::Event::Closed)
                        {
                            m_State = AppState::Exit;
                            m_Window.close();
                        }
                        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::I)
                        {
                            inventoryVisible = !inventoryVisible;
                        }
                    }
                    ImGui::SFML::Update(m_Window, m_GameClock.restart());

                    // Up-Down Movement
                    if (InputHandler::Instance()->keyDown(Settings::get().moveForwardKey))
                    {
                        player.setLinearVelocity({player.getLinearVelocity().x, -PLAYER_SPEED});
                    }
                    else if (InputHandler::Instance()->keyDown(Settings::get().moveBackwardKey))
                    {
                        player.setLinearVelocity({player.getLinearVelocity().x, PLAYER_SPEED});
                    }
                    else
                    {
                        player.setLinearVelocity({player.getLinearVelocity().x, 0});
                    }
                    // Left-Right Movement
                    if (InputHandler::Instance()->keyDown(Settings::get().moveRightKey))
                    {
                        player.setLinearVelocity({PLAYER_SPEED, player.getLinearVelocity().y});
                    }
                    else if (InputHandler::Instance()->keyDown(Settings::get().moveLeftKey))
                    {
                        player.setLinearVelocity({-PLAYER_SPEED, player.getLinearVelocity().y});
                    }
                    else
                    {
                        player.setLinearVelocity({0, player.getLinearVelocity().y});
                    }
                    // Rotation
                    mousePosition = InputHandler::Instance()->getMousePosition(m_Window);

                    ImGui::Begin("Hello, world!");
                    ImGui::Begin("Hello, world!", nullptr, ImGuiWindowFlags_None);
                    if (ImGui::Button("Attack Enemy"))
                    {
                        // When button is clicked, damage the enemy
                        meleeEnemy.setCurrentHp(meleeEnemy.getCurrentHp() - 10);
                        std::cout << "Enemy HP: " << meleeEnemy.getCurrentHp() << std::endl;
                    }

                    if (ImGui::Button("Go North"))
                    {
                        if (room_list[room_index].getIsRoomLoaded() and !level_index->blockNorth)
                        {
                            room_index = level_index->getRoom();
                            room_list[room_index].unload();
                            room_list[room_index].setIsRoomLoaded(false);
                            if (level_index->getNorth() == nullptr)
                            {
                                tempRoom = Level(room_list.size());
                                currentRoom.push_back(tempRoom);
                                level_index->setNorth(&currentRoom.back());
                            }

                            level_index = level_index->getNorth();
                            level_index->euclidifier(currentRoom);
                            room_index = level_index->getRoom();
                            std::cout << "Room: " << level_index->getRoom() << " X: " << level_index->getMapX() << ", Y: " << level_index->getMapY() << std::endl;

                        }
                        else
                        {
                            std::cout << "No Permission to Enter" << std::endl;
                        }

                        room_list[room_index].load();
                        room_list[room_index].setIsRoomLoaded(true);
                    }

                    if (ImGui::Button("Go East"))
                    {
                        if (room_list[room_index].getIsRoomLoaded() and !level_index->blockEast)
                        {
                            room_index = level_index->getRoom();
                            room_list[room_index].unload();
                            room_list[room_index].setIsRoomLoaded(false);
                            if (level_index->getEast() == nullptr)
                            {
                                tempRoom = Level(room_list.size());
                                currentRoom.push_back(tempRoom);
                                level_index->setEast(&currentRoom.back());
                            }

                            level_index = level_index->getEast();
                            level_index->euclidifier(currentRoom);
                            room_index = level_index->getRoom();
                            std::cout << "Room: " << level_index->getRoom() << " X: " << level_index->getMapX() << ", Y: " << level_index->getMapY() << std::endl;

                        }
                        else
                        {
                            std::cout << "No Permission to Enter" << std::endl;
                        }

                        room_list[room_index].load();
                        room_list[room_index].setIsRoomLoaded(true);
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Go West"))
                    {
                        if (room_list[room_index].getIsRoomLoaded() and !level_index->blockWest)
                        {
                            room_index = level_index->getRoom();
                            room_list[room_index].unload();
                            room_list[room_index].setIsRoomLoaded(false);
                            if (level_index->getWest() == nullptr)
                            {
                                tempRoom = Level(room_list.size());
                                currentRoom.push_back(tempRoom);
                                level_index->setWest(&currentRoom.back());
                            }

                            level_index = level_index->getWest();
                            level_index->euclidifier(currentRoom);
                            room_index = level_index->getRoom();
                            std::cout << "Room: " << level_index->getRoom() << " X: " << level_index->getMapX() << ", Y: " << level_index->getMapY() << std::endl;
                        }
                        else
                        {
                            std::cout << "No Permission to Enter" << std::endl;
                        }

                        room_list[room_index].load();
                        room_list[room_index].setIsRoomLoaded(true);
                    }

                    if (ImGui::Button("Go South"))
                    {
                        if (room_list[room_index].getIsRoomLoaded() and !level_index->blockSouth)
                        {
                            room_index = level_index->getRoom();
                            room_list[room_index].unload();
                            room_list[room_index].setIsRoomLoaded(false);
                            if (level_index->getSouth() == nullptr)
                            {
                                tempRoom = Level(room_list.size());
                                currentRoom.push_back(tempRoom);
                                level_index->setSouth(&currentRoom.back());
                            }

                            level_index = level_index->getSouth();
                            level_index->euclidifier(currentRoom);
                            room_index = level_index->getRoom();
                            std::cout << "Room: " << level_index->getRoom() << " X: " << level_index->getMapX() << ", Y: " << level_index->getMapY() << std::endl;
                        }
                        else
                        {
                            std::cout << "No Permission to Enter" << std::endl;
                        }

                        room_list[room_index].load();
                        room_list[room_index].setIsRoomLoaded(true);
                    }

                    // Display enemy health
                    ImGui::Text("Enemy Health: %d/%d", meleeEnemy.getCurrentHp(), meleeEnemy.getMaxHp());
                    ImGui::End();

                    ImGui::End();

                    if (meleeEnemy.getCurrentHp() <= 0)
                    {
                        if (meleeEnemy.bm_isSpawned)
                        {
                            b2Vec2 tmpVec = meleeEnemy.getPosition();
                            meleeEnemy.Despawn();
                            meleeEnemy.drop(experiences, tmpVec);
                        }
                    }

                    for (auto& exp : experiences)
                    {
                        if (!exp.bm_isSpawned)
                        {
                            auto tmp = exp.getPositionStart();
                            exp.Spawn(m_WorldId, tmp, 10);
                        }
                    }

                    // Update loop
                    player.update();
                    // update player rotation
                    b2Vec2 relativePos{
                        static_cast<float>(mousePosition.x) - player.getPosition().x * PPM,
                        static_cast<float>(mousePosition.y) - player.getPosition().y * PPM
                    };
                    float rotation = atan2(relativePos.y, relativePos.x);
                    player.setRotation(b2MakeRot(rotation - PI / 2));

                    if (meleeEnemy.getCurrentHp() > 0)
                    {
                        meleeEnemy.update(player);
                        meleeEnemy.updateRot(player.getPosition());
                    }

                    InputHandler::Instance()->update();

                    // render loop
                    m_Window.clear();
                    if (room_list[room_index].getIsRoomLoaded())
                    {
                        //Render the room with the offset to center it on screen
                        room_list[room_index].render(m_Window);
                    }
                    player.render(m_Window);

                    if (meleeEnemy.getCurrentHp() > 0)
                        meleeEnemy.render(m_Window);

                    for (auto& exp : experiences)
                    {
                        exp.render(m_Window);
                    }
                    if (inventoryVisible)
                    {
                        inventory.drawSlots(m_Window, event, WINDOW_HEIGHT, WINDOW_WIDTH);
                    }
                    //render imgui
                    ImGui::SFML::Render(m_Window);
                    //display everything
                    m_Window.display();
                    //simulate physics
                    b2World_Step(m_WorldId, timeStep, subStepCount);
                }

                //ending the program, destructing all objects
                //destroying the created world
                if (room_list[room_index].getIsRoomLoaded())
                {
                    room_list[room_index].unload();
                }
                b2DestroyWorld(m_WorldId);
                std::cout << "player: " << player.bm_isSpawned << std::endl;
                player.Despawn();

                // Return to menu if still open
                if (m_Window.isOpen())
                    m_State = AppState::Menu;
                break;
            }
        default:
            break;
        }
    }

    // Shutdown ImGui-SFML
    ImGui::SFML::Shutdown();
}
